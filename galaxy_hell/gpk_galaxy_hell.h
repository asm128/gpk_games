#include "gpk_galaxy_hell_ships.h"

#include "gpk_galaxy_hell_deco.h"

#include "gpk_galaxy_hell_draw.h"

#include "gpk_game.h"

#include "gpk_view_color.h"

#include "gpk_input.h"
#include "gpk_label.h"

#include "gpk_system_event.h"

#include <mutex>

#ifndef GPK_GALAXY_HELL_H_293874239874
#define GPK_GALAXY_HELL_H_293874239874

nmsp ghg
{
	GPK_USING_TYPEINT();
	
	stxp ::gpk::u1_t	MAX_PLAYERS				= 4;
	stxp ::gpk::u2_t	MAX_ORBITER_COUNT		= 6;

#pragma pack(push, 1)
	stxp ::gpk::astatic<::gpk::bgra, 16>	PLAYER_COLORS	= 
		{ 0xFF00FF00U	// GREEN
		, ::gpk::PURPLE
		, 0xFF0000FFU	// BLUE
		, 0xFFFFFF00U	// CYAN
		, 0xFFFF00FFU	// MAGENTA
		, 0xFF00FFFFU	// YELLOW
		, 0xFFFF0000U	// RED
		};

	GDEFINE_ENUM_TYPE(PLAY_TYPE, ::gpk::u0_t);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, FreeRoam		, 0);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Campaign		, 1);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Deathmatch	, 2);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, CTF			, 3);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Speedrun		, 4);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Ambush		, 5);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Circuit		, 6);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Defense		, 7);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Capture		, 8);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Assassination	, 9);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Worldscape	, 0xA);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Skyscape		, 0xB);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Seascape		, 0xC);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Orbitscape	, 0xD);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Systemscape	, 0xE);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Tactical		, 0xF);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Interception	, 0x10);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Excavation	, 0x11);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Rescue		, 0x12);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Sabotage		, 0x13);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Spy			, 0x14);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Extermination	, 0x15);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Assault		, 0x16);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Duel			, 0x17);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Hive			, 0x18);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Disruption	, 0x19);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Survival		, 0x1A);
	GDEFINE_ENUM_VALUE(PLAY_TYPE, Escort		, 0x1B);
	//GDEFINE_ENUM_VALUE(PLAY_TYPE, , 0x1C);
	//GDEFINE_ENUM_VALUE(PLAY_TYPE, , 0x1D);
	//GDEFINE_ENUM_VALUE(PLAY_TYPE, , 0x1E);
	//GDEFINE_ENUM_VALUE(PLAY_TYPE, , 0x1F);

	GDEFINE_ENUM_TYPE(PLAY_MODE, u0_t);
	GDEFINE_ENUM_VALUE(PLAY_MODE, Arcade		, 0);
	GDEFINE_ENUM_VALUE(PLAY_MODE, VR			, 1);

	stct SPlayState {
		::gpk::SGameSetup		PlaySetup				= {2};
		PLAY_MODE				PlayMode				= (PLAY_MODE)PLAY_MODE_VR;

		::gpk::f3_t					TimeStage				= 0;
		::gpk::f3_t					TimeRealStage			= 0;

		::gpk::SGameState		GlobalState;

		::gpk::SStageSetup		Constants				= {1, 1};
		::gpk::SRelativeSpeed	BackgroundSpeed;
		::gpk::SRelativeTime	SimulatedTime;

		stxp	::gpk::f2_t			Slowing					= -.35f;
		stxp	::gpk::f2_t			Fasting					= .45f;
	};
	 
	stct SShipController {
		::gpk::u0_t				Forward					: 1;
		::gpk::u0_t				Back					: 1;
		::gpk::u0_t				Left					: 1;
		::gpk::u0_t				Right					: 1;
		::gpk::u0_t				Turbo					: 1;
	};
#pragma pack(pop)

	stct SShipPilot : ::gpk::SPlayer {};

	stct SGalaxyHell {
		::ghg::SShipManager					ShipState				= {};
		::ghg::SDecoState					DecoState				= {};	
		::ghg::SPlayState					PlayState				= {};
		::gpk::aobj<::ghg::SShipPilot>		Pilots					= {};
		::gpk::apod<::ghg::SShipController>	ShipControllers			= {};

		::ghg::SGalaxyHellDrawCache			DrawCache;
		::std::mutex						LockUpdate;

		::gpk::err_t						PilotCreate				(cnst ::ghg::SShipPilot & shipPilot)			{
			gpk_necs(Pilots.push_back(shipPilot));
			rtrn ShipControllers.push_back({});
		}

		::gpk::err_t						PilotsReset				()			{
			while(Pilots.size() < PlayState.Constants.Players) {
				sc_t									text [64]				= {};
				::gpk::sprintf_s(text, "Player %i", Pilots.size() + 1);
				gpk_necs(Pilots.push_back({::gpk::label(text), PLAYER_COLORS[Pilots.size() % ::gpk::size(PLAYER_COLORS)]}));
			}
			rtrn ShipControllers.resize(PlayState.Constants.Players);
		}

		::gpk::err_t						Save					(::gpk::au0_t & output)		cnst	{
			gpk_necs(::gpk::savePOD(output, PlayState));
			for(::gpk::u2_t iPlayer = 0; iPlayer < PlayState.Constants.Players; ++iPlayer) {
				gpk_necs(::gpk::saveView(output, Pilots[iPlayer].Name));
				gpk_necs(::gpk::savePOD(output, Pilots[iPlayer].Color));
			}
			gpk_necs(::gpk::saveView(output, ShipControllers));
			gpk_necs(ShipState.Save(output));
			rtrn 0;
		}

		::gpk::err_t						Load					(::gpk::vcu0_t & input) {
			::std::lock_guard						lock(LockUpdate);
			::gpk::view<cnst ::ghg::SPlayState>	readPlayState			= {};
			gpk_necs(::gpk::loadPOD(input, PlayState));
			gpk_necs(Pilots.resize(PlayState.Constants.Players));
			for(::gpk::u2_t iPlayer = 0; iPlayer < Pilots.size(); ++iPlayer) {
				gpk_necall(::gpk::loadLabel(input, Pilots[iPlayer].Name), "iPlayer %i", iPlayer);
				gpk_necall(::gpk::loadPOD(input, Pilots[iPlayer].Color), "iPlayer %i", iPlayer);
			}
			ShipControllers.clear();
			gpk_necs(::gpk::loadView(input, ShipControllers));
			gpk_necs(ShipState.Load(input));
			rtrn 0;
		}
	};

	::gpk::err_t		stageSetup				(::ghg::SGalaxyHell & solarSystem);
	::gpk::err_t		solarSystemSetup		(::ghg::SGalaxyHell & solarSystem, cnst ::gpk::n2u1_t & windowSize);
	::gpk::err_t		solarSystemReset		(::ghg::SGalaxyHell & solarSystem); 
	::gpk::err_t		solarSystemDraw			(cnst ::ghg::SGalaxyHell & solarSystem, ::ghg::SGalaxyHellDrawCache & drawCache, ::std::mutex & lockUpdate);
	::gpk::err_t		solarSystemUpdate		(::ghg::SGalaxyHell & solarSystem, ::gpk::f3_t secondsLastFrame, cnst ::gpk::SInput & input, ::gpk::vpobj<::gpk::SEventSystem> frameEvents);
	::gpk::err_t		solarSystemLoad			(::ghg::SGalaxyHell & world,::gpk::vcsc_t filename);
	::gpk::err_t		solarSystemSave			(cnst ::ghg::SGalaxyHell & world,::gpk::vcsc_t filename);
	
	::gpk::err_t		getLightArraysFromDebris
		( cnst ::ghg::SDecoState	& decoState
		, ::gpk::an3f32				& lightPoints
		, ::gpk::a8bgra				& lightColors
		, cnst ::gpk::vc8bgra		& debrisColors
		);

	::gpk::err_t		getLightArraysFromShips
		( cnst ::ghg::SShipManager	& shipState
		, ::gpk::an3f32				& lightPoints
		, ::gpk::a8bgra				& lightColors
		);

	::gpk::err_t		getLightArrays
		( cnst ::ghg::SShipManager	& shipState
		, cnst ::ghg::SDecoState	& decoState
		, ::gpk::an3f32				& lightPoints
		, ::gpk::a8bgra				& lightColors
		, cnst ::gpk::vc8bgra		& debrisColors
		);

	::gpk::err_t		drawOrbiter
		( cnst ::ghg::SShipManager		& shipState
		, cnst ::gpk::u2_t				iPartEntity
		, cnst ::gpk::rgbaf			& shipColor	
		, cnst ::gpk::f2_t					animationTime
		, cnst ::gpk::m4f32			& matrixVP
		, ::gpk::g8bgra					& targetPixels
		, ::gpk::gu32					depthBuffer
		, ::ghg::SGalaxyHellDrawCache	& drawCache
		);
}

#endif // GPK_GALAXY_HELL_H_293874239874
		  