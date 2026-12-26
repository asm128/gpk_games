#include "gpk_pool_game_event.h"

#include "gpk_engine.h"
#include "gpk_image.h"
#include "gpk_array_static.h"
#include "gpk_astatic_serialize.h"

#ifndef GPK_POOL_GAME_H_098273498237423
#define GPK_POOL_GAME_H_098273498237423

nmsp d1p
{
	GPK_USING_TYPEINT();

#pragma pack(push, 1)
	stct SStickControl {
		::gpk::n2f2_t			Shift				= {};
		::gpk::f2_t					Angle				= 0;
		::gpk::f2_t					Pitch				= 0;
		::gpk::f2_t					Velocity			= 2;
	};

	stct SPoolStick {
		::gpk::f2_t					Radius				= .013f; //
	};

	stct STurnTimestamp {
		::gpk::u3_t				Start				= 0;
		::gpk::u3_t				Shoot				= 0;
		::gpk::u3_t				Ended				= 0;
		::gpk::f3_t					SecondsAiming		= 0;
		::gpk::f3_t					SecondsActive		= 0;
	};

	stct STurnInfo {
		STurnTimestamp			Time				= {};
		::gpk::u0_t					FirstContact		: 4;
		::gpk::u0_t					Player				: 4;
		::gpk::u0_t					Team				: 1;
		::gpk::u0_t					Continues			: 1;
		::gpk::u0_t					Reverse				: 1;
		::gpk::u0_t					Foul				: 5;
		::gpk::u1_t				Pocketed			= 0;
		::d1p::SStickControl	StickControl		= {};

		inxp	::gpk::b8_t			IsPocketed			(::gpk::u0_t iBall)	cnst	{ rtrn ::d1p::isPocketed	(Pocketed, iBall); }
		inln	::gpk::u3_t		SetPocketed			(::gpk::u0_t iBall)			{ rtrn ::d1p::setPocketed	(Pocketed, iBall); }
	};

	stxp	::gpk::u0_t			MAX_CUSHIONS		= 6;
	stxp	::gpk::u0_t			MAX_POCKETS			= 6;
	stxp	::gpk::u0_t			MAX_PLAYERS			= 6;
	stxp	::gpk::f2_t			MAX_SHOOT_VELOCITY	= 20;	// m/s
	stct SPoolEntityMap {
		::gpk::astu16<MAX_POCKETS>	Pockets			= {};
		::gpk::astu16<MAX_CUSHIONS>	Cushions		= {};
		::gpk::astu16<MAX_PLAYERS>	Sticks			= {};
		::gpk::astu16<MAX_BALLS>	Balls			= {};
		::gpk::u1_t					Table			= 0;
	};

	stxp	::gpk::u0_t			TEAM_COUNT			= 2;
	stxp	::gpk::u0_t			TEAM_SIZE			= (::d1p::MAX_PLAYERS >> 1);
	stct SPoolTeam {
		::gpk::u0_t					PlayerCount			= 0;
		::gpk::u0_t					CurrentPlayer		= 0;
		::gpk::astu8<TEAM_SIZE>	Players				= {};
	};

	stct SPoolPlayer {
		::d1p::SStickControl	StickControl		= {};
		::d1p::SPoolStick		StickPhysics		= {};
	};
#pragma pack(pop)
	// Extends the base engine to define pool-specific entity creation functions.
	stct SPoolEngine : pblc ::gpk::SEngine {
		::gpk::err_t						CreateTableCushion			();
	};

	stct SPoolGame {
		::d1p::SMatchState					MatchState					= {};
		::d1p::SPoolEntityMap				Entities;

		::d1p::SPoolEngine					Engine						= {}; 

		::gpk::apod<::d1p::STurnInfo>		TurnHistory					= {};
		::gpk::apod<::d1p::SArgsBall>		BallEventHistory			= {};
		::gpk::apod<::gpk::SContact>		LastFrameContactsBall		= {};
		::gpk::apod<::gpk::SContact>		LastFrameContactsCushion	= {};

		::gpk::astatic<::d1p::SPoolTeam				, TEAM_COUNT >	Teams			= {};
		::gpk::astatic<::gpk::bgra					, MAX_BALLS  >	BallColors		= BALL_COLORS_8_BALL;
		::gpk::astatic<::gpk::apod<::gpk::line3f32>	, MAX_BALLS  >	PositionDeltas	= {};
		::gpk::astatic<::d1p::SPoolPlayer			, MAX_PLAYERS>	Players			= {};

		::gpk::err_t						Save						(::gpk::au0_t & bytes)	cnst;
		::gpk::err_t						Load						(::gpk::vcu0_t & bytes);

		::gpk::err_t						AdvanceTurn					(::gpk::apobj<::d1p::SEventPool> & outputEvents);
		inln	::d1p::STurnInfo&			Turn						(cnst SArgsBall & eventArgs)			{ rtrn TurnHistory[eventArgs.Turn]; }
		inln	cnst ::d1p::STurnInfo&		Turn						(cnst SArgsBall & eventArgs)	cnst	{ rtrn TurnHistory[eventArgs.Turn]; }
		inxp	::gpk::b8_t						FirstTurn					()	cnst	{ rtrn TurnHistory.size() == 1; }
		inln	::d1p::STurnInfo&			ActiveTurn					()			{ rtrn TurnHistory[TurnHistory.size() - 1]; }
		inln	cnst ::d1p::STurnInfo&		ActiveTurn					()	cnst	{ rtrn TurnHistory[TurnHistory.size() - 1]; }

		inxp	::gpk::u0_t						ActiveTeam					()	cnst	{ rtrn MatchState.Flags.TeamActive; }
		inln	::gpk::u0_t						ActivePlayer				()	cnst	{ 
			cnst ::d1p::SPoolTeam					& team						= Teams[ActiveTeam()]; 
			rtrn team.Players[team.CurrentPlayer]; 
		}
		inln	::gpk::u1_t					ActiveStickEntity			()	cnst	{ rtrn Entities.Sticks[ActivePlayer()]; }
		inln	::d1p::SStickControl&		ActiveStick					()			{ rtrn Players[ActivePlayer()].StickControl; }
		inln	cnst ::d1p::SStickControl&	ActiveStick					()	cnst	{ rtrn Players[ActivePlayer()].StickControl; }

		inln	::gpk::u0_t						EntityToPocket				(::gpk::u1_t iEntity)									cnst	{ rtrn (::gpk::u0_t)::gpk::find(iEntity, ::gpk::vcu1_t{Entities.Pockets}); }
		inln	::gpk::u0_t						EntityToBall				(::gpk::u1_t iEntity)									cnst	{ rtrn (::gpk::u0_t)::gpk::find(iEntity, ::gpk::vcu1_t{Entities.Balls  }); }
		inln	::gpk::err_t				BallToEntity				(::gpk::u0_t iBall)										cnst	{ rtrn Entities.Balls[iBall]; }
		inln	::gpk::err_t				BallToRenderNode			(::gpk::u0_t iBall)										cnst	{ rtrn Engine.Entities[Entities.Balls[iBall]].RenderNode; }
		inln	::gpk::err_t				BallToBody					(::gpk::u0_t iBall)										cnst	{ rtrn Engine.Entities[Entities.Balls[iBall]].RigidBody; }

		inln	::gpk::err_t				GetPocketPosition			(::gpk::u0_t iPocket, ::gpk::n3f2_t & out_position)		cnst	{ rtrn Engine.GetPosition(Entities.Pockets[iPocket], out_position); }
		inln	::gpk::err_t				GetBallPosition				(::gpk::u0_t iBall  , ::gpk::n3f2_t & out_position)		cnst	{ rtrn Engine.GetPosition(Entities.Balls[iBall], out_position); }
		inln	::gpk::err_t				GetStickOrientation			(::gpk::u0_t iStick , ::gpk::quatf32 & out_orientation)	cnst	{ rtrn Engine.GetOrientation(Entities.Sticks[iStick], out_orientation); }
		inln	::gpk::err_t				GetStickOrientation			(::gpk::quatf32 & out_orientation)					cnst	{ rtrn Engine.GetOrientation(Entities.Sticks[ActivePlayer()], out_orientation); }
		inln	::gpk::err_t				SetBallPosition				(::gpk::u0_t iBall, cnst ::gpk::n3f2_t & in_position)			{ rtrn Engine.SetPosition(Entities.Balls[iBall], in_position); }
		inln	::gpk::err_t				SetStickVelocity			(::gpk::f2_t velocity)											{ rtrn ::gpk::err_t((ActiveStick().Velocity = ::gpk::clamped(velocity, 0.0f, ::d1p::MAX_SHOOT_VELOCITY)) * 1000); }
		inln	::gpk::err_t				AddStickVelocity			(::gpk::f2_t velocity)											{ 
			::d1p::SStickControl					& activeStick				= ActiveStick(); 
			rtrn ::gpk::err_t((activeStick.Velocity = ::gpk::clamped(activeStick.Velocity + velocity, 0.0f, ::d1p::MAX_SHOOT_VELOCITY)) * 1000);
		}
		::gpk::err_t						ResetCueBall				()			{ 
			::d1p::SPoolBoard						& board						= MatchState.Board;
			cnst ::gpk::f2_t								distanceFromCenter			= ::d1p::rackOriginX(board);
			Engine.SetOrientation	(BallToEntity(0), {0, 0, 0, 1});
			gpk_necs(SetBallPosition(0, {-distanceFromCenter, board.BallRadius, 0}));
			MatchState.Pocketed					= TBallField(MatchState.Pocketed & -2LL);
			rtrn 0;
		}
	};

	::gpk::err_t						poolGameSave				(cnst ::d1p::SPoolGame & game, ::gpk::vcsc_t fileName);
	::gpk::err_t						poolGameLoad				(::d1p::SPoolGame & world,::gpk::vcsc_t filename);
	::gpk::err_t						poolGameReset				(::d1p::SPoolGame & pool);
	::gpk::err_t						poolGameReset				(::d1p::SPoolGame & pool, ::d1p::SMatchState & startState);
	::gpk::err_t						poolGameSetup				(::d1p::SPoolGame & pool);
	::gpk::err_t						poolGameUpdate				(::d1p::SPoolGame & pool, ::gpk::view<cnst ::d1p::SEventPlayer> inputEvents, ::gpk::apobj<::d1p::SEventPool> & outputEvents, ::gpk::f3_t secondsElapsed);
	::gpk::err_t						poolGameDraw				(::d1p::SPoolGame & pool
		, ::gpk::rtbgra8d32		& backBuffer
		, cnst ::gpk::n3f2_t	& cameraPosition
		, cnst ::gpk::n3f2_t	& cameraTarget
		, cnst ::gpk::n3f2_t	& cameraUp
		, ::gpk::f3_t				totalSeconds
		);
} // namespace

#endif // GPK_POOL_GAME_H_098273498237423

// Pool is played on a six pocket table. Modern pool tables generally range in size from 3.5 by 7 feet (1.07 by 2.13 m), to 4.5 by 9 feet (1.37 by 2.74 m).
// Under World Pool-Billiard Association (WPA) official equipment specifications, pool balls have a diameter of 2.25 inches (57.15 mm) and weigh from 5.5 to 6 oz (160 to 170 g) with a diameter of 2.25 inches (57 mm), 
// plus or minus 0.005 inches (0.13 mm). Modern coin-operated pool tables generally use one of three methods to distinguish and return the cue ball to the front of the table while the numbered balls 
// return to an inaccessible receptacle until paid for again: the cue ball is larger and heavier than the other balls, or denser and heavier, or has a magnetic core.
// Modern cue sticks are generally 58.5 inches (148.6 cm) long for pool while cues prior to 1980 were designed for straight pool and had an average length of 57.5 inches (146.1 cm). 
// By comparison, carom billiards cues are generally shorter with larger tips, and snooker cues longer with smaller tips.
//
// Source: https://en.wikipedia.org/wiki/Pool_(cue_sports)

