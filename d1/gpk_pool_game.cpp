#include "gpk_pool_game_update.h"

::gpk::err_t		d1p::SPoolGame::AdvanceTurn	(::gpk::apobj<::d1p::SEventPool> & outputEvents) { 
	::d1p::SMatchFlags		& matchFlags				= MatchState.Flags;
	if(matchFlags.GameOver)
		rtrn 0;

	if(ActiveTurn().Continues) 
		ActiveTurn().Continues	= false;
	else {
		++Teams[matchFlags.TeamActive].CurrentPlayer;
		Teams[matchFlags.TeamActive].CurrentPlayer %= Teams[matchFlags.TeamActive].PlayerCount;
		++matchFlags.TeamActive;
	}
	gpk_necs(Engine.SetHidden(ActiveStickEntity(), false));
	::d1p::STurnInfo							newTurn					= {{(::gpk::u3_t)::gpk::timeCurrentInMs()}, 0, ActivePlayer(), ActiveTeam()};
	cnst ::d1p::SArgsMatchEvent				argsMatch				= {MatchState.TotalSeconds, (::gpk::u1_t)TurnHistory.push_back(newTurn)};
	rtrn ::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_TurnStart, argsMatch);	// Report turn start for player
}

::gpk::err_t		d1p::SPoolGame::Save						(::gpk::au0_t & bytes)	cnst	{
	gpk_necs(::gpk::savePOD (bytes, MatchState		));
	gpk_necs(::gpk::saveView(bytes, ::gpk::view<cnst ::d1p::SPoolTeam	>{Teams		}));
	gpk_necs(::gpk::saveView(bytes, ::gpk::view<cnst ::gpk::bgra		>{BallColors}));
	gpk_necs(::gpk::savePOD (bytes, Entities		));
	gpk_necs(::gpk::saveView(bytes, TurnHistory		));
	gpk_necs(::gpk::saveView(bytes, BallEventHistory));
	rtrn Engine.Save(bytes);
}

::gpk::err_t		d1p::SPoolGame::Load						(::gpk::vcu0_t & bytes)			{
	gpk_necs(::gpk::loadPOD (bytes, MatchState		));
	gpk_necs(::gpk::loadView(bytes, Teams			));
	gpk_necs(::gpk::loadView(bytes, BallColors		));
	gpk_necs(::gpk::loadPOD (bytes, Entities		));
	gpk_necs(::gpk::loadView(bytes, TurnHistory		));
	gpk_necs(::gpk::loadView(bytes, BallEventHistory));
	rtrn Engine.Load(bytes);
}

sttc	::gpk::err_t	poolGameUpdateShot		(::d1p::SPoolGame & pool, ::gpk::apobj<::d1p::SEventPool> & outputEvents, ::gpk::f3_t secondsElapsed) {
	for(::gpk::u0_t iBall = 0; iBall < pool.MatchState.CountBalls; ++iBall) {
		cnst ::gpk::u2_t			lastDelta				= pool.PositionDeltas[iBall].push_back({});
		pool.GetBallPosition(iBall, pool.PositionDeltas[iBall][lastDelta].A);
	}

	gpk_necs(::d1p::poolGamePhysicsUpdate(pool, outputEvents, secondsElapsed));

	cnst ::gpk::f2_t				radius					= pool.MatchState.Board.BallRadius;
	cnst ::gpk::f2_t				diameter				= radius * 2;
	::gpk::SEngine			& engine				= pool.Engine;
	for(::gpk::u0_t iBall = 0; iBall < pool.MatchState.CountBalls; ++iBall) {
		if(engine.IsPhysicsActive(pool.Entities.Balls[iBall])) {
			cnst ::gpk::u2_t			lastDelta				= pool.PositionDeltas[iBall].size() - 1;
			::gpk::line3f32			& delta					= pool.PositionDeltas[iBall][lastDelta];
			pool.GetBallPosition(iBall, delta.B);
			::gpk::SBodyForces		& forces				= engine.Integrator.Forces[engine.GetRigidBody(pool.BallToEntity(iBall))];
			cnst ::gpk::n3f2_t		rotationResult			= (delta.B - delta.A) / diameter * ::gpk::math_2pi;
			forces.Rotation		+= {rotationResult.z, 0, -rotationResult.x};
		}
		if(pool.PositionDeltas[iBall].size() > 10) {
			for(::gpk::u2_t iDelta = 0; iDelta < pool.PositionDeltas[iBall].size(); ++iDelta) {
				if(false == engine.IsPhysicsActive(pool.BallToEntity(iBall)))
					pool.PositionDeltas[iBall].remove_unordered(iDelta--);
			}
		}
	}
	rtrn 0;
}
::gpk::err_t			d1p::poolGameUpdate		(::d1p::SPoolGame & pool, ::gpk::view<cnst ::d1p::SEventPlayer> inputEvents, ::gpk::apobj<::d1p::SEventPool> & outputEvents, ::gpk::f3_t secondsElapsed) {
	pool.LastFrameContactsBall		.clear();
	pool.LastFrameContactsCushion	.clear();

	cnst ::gpk::u2_t			eventOffset				= outputEvents.size();

	::gpk::SEngine			& engine				= pool.Engine;
	if(pool.MatchState.Flags.PhysicsActive) {
		gpk_necs(::poolGameUpdateShot(pool, outputEvents, secondsElapsed));
		pool.ActiveTurn().Time.SecondsActive	+= secondsElapsed;
	}
	else { // Set the stick origin to the position of the cue ball
		::gpk::n3f2_t				ballPosition			= {};
		pool.GetBallPosition(0, ballPosition);
		engine.SetPosition(pool.ActiveStickEntity(), ballPosition);
		gpk_necs(engine.Update(secondsElapsed));


		gpk_necs(::d1p::processInputEvents(pool, inputEvents, outputEvents));
		pool.MatchState.TotalSeconds += secondsElapsed;
		if(pool.TurnHistory.size())
			pool.ActiveTurn().Time.SecondsAiming	+= secondsElapsed;
	}

	gpk_necs(::d1p::evaluateTurnProgress(pool, outputEvents, eventOffset));

	rtrn 0;
}


::gpk::err_t	debugPrintMatchFlags	(cnst ::d1p::SMatchFlags & matchFlags) { 
	info_printf("Match flags:"
		"\nTeamActive    : %i"
		"\nTeamStripped  : %i"
		"\nStrippedChosen: %i"
		"\nPhysicsActive : %i"
		"\nGameOver      : %i"
		"\nNotInHand     : %i"
		"\nInHandAnywhere: %i"
		"\nUnusedBit     : %i"
		, (::gpk::s2_t)matchFlags.TeamActive			
		, (::gpk::s2_t)matchFlags.TeamStripped		
		, (::gpk::s2_t)matchFlags.StrippedChosen		
		, (::gpk::s2_t)matchFlags.PhysicsActive		
		, (::gpk::s2_t)matchFlags.GameOver			
		, (::gpk::s2_t)matchFlags.NotInHand			
		, (::gpk::s2_t)matchFlags.InHandAnywhere		
		, (::gpk::s2_t)matchFlags.UnusedBit				
		);
	rtrn 0;
}

::gpk::err_t	d1p::debugPrintMatchState	(cnst ::d1p::SMatchState & matchState) { 
	info_printf("Match state:"
		"\nSeed         : %llu"
		"\nTimeStart    : %llu"
		"\nTotalSeconds : %f"
		"\nMode         : %s"
		"\nCountBalls   : %u"
		"\nLastPocketTeam0: %u"
		"\nLastPocketTeam1: %u"
		, matchState.Seed
		, matchState.TimeStart
		, (::gpk::f2_t)matchState.TotalSeconds
		, ::gpk::get_value_namep(matchState.Mode)
		, matchState.CountBalls
		, (::gpk::s2_t)matchState.TeamInfo.LastPocketTeam0
		, (::gpk::s2_t)matchState.TeamInfo.LastPocketTeam1
		);
	::debugPrintMatchFlags(matchState.Flags);
	rtrn 0;
}

::gpk::err_t	d1p::debugPrintStickControl	(cnst ::d1p::SStickControl & stickControl) { 
	info_printf("Stick control:"
		"\nShift     : {%f, %f}"
		"\nAngle     : %f"
		"\nPitch     : %f"
		"\nVelocity  : %f"
		, gpk_xy(stickControl.Shift)
		, stickControl.Angle		
		, stickControl.Pitch		
		, stickControl.Velocity	
		);
	rtrn 0;
}

::gpk::err_t	d1p::debugPrintTurnInfo		(cnst ::d1p::STurnInfo & turnInfo) { 
	info_printf("Turn info:"
		"\nTimeStart   : %lli"
		"\nTimeShoot   : %lli"
		"\nTimeEnded   : %lli"
		"\nFirstContact: %i"
		"\nPlayer      : %i" 
		"\nTeam        : %i"
		"\nContinues   : %i" 
		"\nReverse     : %i" 
		"\nFoul        : %i"
		//"\nOrientation : " QUAT_F32
		, turnInfo.Time.Start
		, turnInfo.Time.Shoot
		, turnInfo.Time.Ended
		, (::gpk::s2_t)turnInfo.FirstContact
		, (::gpk::s2_t)turnInfo.Player
		, (::gpk::s2_t)turnInfo.Team
		, (::gpk::s2_t)turnInfo.Continues
		, (::gpk::s2_t)turnInfo.Reverse
		, (::gpk::s2_t)turnInfo.Foul
		//, gpk_xyzw(turnInfo.Orientation)
		);
	::d1p::debugPrintStickControl(turnInfo.StickControl);
	rtrn 0;
}
