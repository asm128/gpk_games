#include "gpk_galaxy_hell_app.h"
#include "gpk_grid_copy.h"
#include "gpk_raster_lh.h"
#include "gpk_file.h"
#include "gpk_deflate.h"
#include "gpk_path.h"
#include "gpk_event_screen.h"
#include "gpk_system_key.h"

usng ::gpk::get_value_namep, ::gpk::get_enum_namep, ::gpk::failed;
GPK_USING_TYPEINT();

sttc	::gpk::err_t	processScreenEvent		(::ghg::SGalaxyHellApp & app, cnst ::gpk::SEventView<::gpk::EVENT_SCREEN> & screenEvent) { 
	switch(screenEvent.Type) {
	dflt: break;
	case ::gpk::EVENT_SCREEN_Close:
	case ::gpk::EVENT_SCREEN_Deactivate: 
		if(app.ActiveState != ::ghg::APP_STATE_Welcome) {
			app.Save(::ghg::SAVE_MODE_AUTO);
			app.ActiveState						= ::ghg::APP_STATE_Home;
		}
		break;
	case ::gpk::EVENT_SCREEN_Create:
	case ::gpk::EVENT_SCREEN_Resize: {
		::gpk::n2<::gpk::u1_t>			newMetrics				= *(cnst ::gpk::n2<::gpk::u1_t>*)screenEvent.Data.begin();
		::gpk::guiUpdateMetrics(*app.DialogDesktop.GUI, newMetrics, true);
		for(::gpk::u2_t iPlayer = 0; iPlayer < app.UIPlay.PlayerUI.size(); ++iPlayer) {
			if(app.UIPlay.PlayerUI[iPlayer].DialogHome.GUI) ::gpk::guiUpdateMetrics(*app.UIPlay.PlayerUI[iPlayer].DialogHome.GUI, newMetrics, true);
			if(app.UIPlay.PlayerUI[iPlayer].DialogPlay.GUI) ::gpk::guiUpdateMetrics(*app.UIPlay.PlayerUI[iPlayer].DialogPlay.GUI, newMetrics, true);
		}

		app.RenderTargetPool.resize(16);
		for(::gpk::u2_t iRT = 0; iRT < 16; ++iRT) {
			app.RenderTargetPool[iRT]->resize(newMetrics);
		}

		app.Game.DrawCache.RenderTargetMetrics = newMetrics;
		::gpk::f3_t						currentRatio			= app.Game.DrawCache.RenderTargetMetrics.y / (::gpk::f3_t)app.Game.DrawCache.RenderTargetMetrics.x;
		::gpk::f3_t						targetRatioY			=  9 / 16.0;
		if(currentRatio >= targetRatioY)
			app.Game.DrawCache.RenderTargetMetrics.y = (::gpk::u1_t)(app.Game.DrawCache.RenderTargetMetrics.x * targetRatioY + .1f);
		else 
			app.Game.DrawCache.RenderTargetMetrics.x = (::gpk::u1_t)(app.Game.DrawCache.RenderTargetMetrics.y / targetRatioY + .1f);
		}
		break;
	}
	rtrn 0;
}

sttc	::gpk::err_t	processTextEvent		(::ghg::SGalaxyHellApp & app, cnst ::gpk::SEventView<::gpk::EVENT_TEXT> & screenEvent) { 
	switch(screenEvent.Type) {
	dflt: break;
	case ::gpk::EVENT_TEXT_Char:
		if(screenEvent.Data[0] >= 0x20 && screenEvent.Data[0] <= 0x7F) {
			if(app.ActiveState == ::ghg::APP_STATE_Welcome)
				app.InputboxText.push_back(screenEvent.Data[0]);
		}
		break;
	}
	rtrn 0;
}

sttc	::gpk::err_t	processKeyboardEvent	(::ghg::SGalaxyHellApp & app, cnst ::gpk::SEventView<::gpk::EVENT_KEYBOARD> & screenEvent) { 
	switch(screenEvent.Type) {
	dflt: break;
	case ::gpk::EVENT_KEYBOARD_Down:
		if(screenEvent.Data[0] == ::gpk::SYSTEM_KEY_Escape) {
			if(app.ActiveState != ::ghg::APP_STATE_Home) {
				app.Save(::ghg::SAVE_MODE_AUTO);
				app.ActiveState				= ::ghg::APP_STATE_Home;
			}
			else { 
				::gpk::b8_t editing = false;
				for(::gpk::u2_t iPlayer = 0; iPlayer < app.TunerPlayerCount->ValueCurrent; ++iPlayer) {
					if(app.UIPlay.PlayerUI[iPlayer].InputBox.Editing) {
						editing = true;
						break;
					}
				}
				if(!editing) {
					app.Game.PlayState.GlobalState.Paused	= false;
					app.ActiveState				= ::ghg::APP_STATE_Play;
				}
			}
		}
		break;
	}
	rtrn 0;
}

sttc	::gpk::err_t	processSystemEvent		(::ghg::SGalaxyHellApp & app, cnst ::gpk::SEventSystem & sysEvent) { 
	switch(sysEvent.Type) {
	dflt: break;
	case ::gpk::SYSTEM_EVENT_Screen		: es_if(failed(::gpk::eventExtractAndHandle<::gpk::EVENT_SCREEN	>(sysEvent, [&app](auto ev) { rtrn processScreenEvent		(app, ev); }))); break;
	case ::gpk::SYSTEM_EVENT_Text		: es_if(failed(::gpk::eventExtractAndHandle<::gpk::EVENT_TEXT		>(sysEvent, [&app](auto ev) { rtrn processTextEvent		(app, ev); }))); break;
	case ::gpk::SYSTEM_EVENT_Keyboard	: es_if(failed(::gpk::eventExtractAndHandle<::gpk::EVENT_KEYBOARD	>(sysEvent, [&app](auto ev) { rtrn processKeyboardEvent	(app, ev); }))); break;
	}
	rtrn 0;
}

::gpk::err_t			ghg::galaxyHellUpdate	(::ghg::SGalaxyHellApp & app, ::gpk::f3_t lastTimeSeconds, cnst ::gpk::pobj<::gpk::SInput> & inputState, ::gpk::vpobj<::gpk::SEventSystem> systemEventsNew) {
	rvis_if(1, app.ActiveState == ::ghg::APP_STATE_Quit);

	gpk_necs(systemEventsNew.for_each([&app](cnst ::gpk::pobj<::gpk::SEventSystem> & sysEvent) { rtrn ::processSystemEvent(app, *sysEvent); }));

	switch(app.ActiveState) {
	case APP_STATE_Init		: {
		::ghg::solarSystemSetup(app.Game, app.Game.DrawCache.RenderTargetMetrics);
		::ghg::guiSetup(app, inputState);

		::gpk::aobj<::gpk::apod<sc_t>>					fileNames					= {};
		::gpk::pathList(app.SavegameFolder, fileNames, app.ExtensionSaveAuto);
		if(fileNames.size()) {
			if(failed(::ghg::solarSystemLoad(app.Game, fileNames[0]))) {
				app.Game.PilotsReset();
			}
		}
		fileNames					= {};
		::gpk::pathList(app.SavegameFolder, fileNames, app.ExtensionProfile);
		app.Players.resize(fileNames.size());

		for(::gpk::u2_t iPlayer = 0; iPlayer < fileNames.size(); ++iPlayer) {
			try {
				gpk_necall(app.Players[iPlayer].Load(fileNames[iPlayer]), "fileNames[iPlayer]: %s", fileNames[iPlayer].begin());
			}
			catch (cnst sc_t * ) {
				app.Players[iPlayer] = {};
			}

		}
		app.TunerPlayerCount->SetValue((::gpk::u0_t)app.Game.PlayState.Constants.Players);
		for(::gpk::u2_t iPilot = 0; iPilot < app.Game.PlayState.Constants.Players; ++iPilot) {
			cnst ::gpk::vcsc_t namePilot	= app.Game.Pilots[iPilot].Name;
			for(::gpk::u2_t iPlayer = 0; iPlayer < app.Game.PlayState.Constants.Players; ++iPlayer) {
				if(iPlayer >= app.Players.size())
					app.AddNewPlayer(namePilot);

				cnst ::gpk::vcsc_t namePlayer	= app.Players[iPlayer].Name;
				if(namePilot == namePlayer) {
					::std::swap(app.Players[iPlayer], app.Players[iPilot]);
					break;
				}
			}
			for(::gpk::u2_t iPlayer = app.Game.PlayState.Constants.Players; iPlayer < app.Players.size(); ++iPlayer) {
				cnst ::gpk::vcsc_t namePlayer	= app.Players[iPlayer].Name;
				if(namePilot == namePlayer) {
					::std::swap(app.Players[iPlayer], app.Players[iPilot]);
					break;
				}
			}
		}
		app.ActiveState					= APP_STATE_Welcome;
		break;
	}
	case  APP_STATE_Welcome:
		if(app.Players.size())
			app.ActiveState					= APP_STATE_Home;
		else {
			//app.DialogDesktop.GUI->Controls.States[app.VirtualKeyboard.IdRoot].Hidden = false;
		}
		break;
	}	 

	cnst ::gpk::b8_t inGame = app.ActiveState == ::ghg::APP_STATE_Play;

	::gpk::view<::ghg::SShipController>		controllerPlayer	= app.Game.ShipControllers;


	cnst ::gpk::SInput								& input				= *app.DialogDesktop.Input;
	if(controllerPlayer.size() && app.Game.PlayState.Constants.Players == 1) {
		controllerPlayer[0].Forward					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Up		] || input.KeyboardCurrent.KeyState['W'];
		controllerPlayer[0].Back					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Down	] || input.KeyboardCurrent.KeyState['S'];
		controllerPlayer[0].Left					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Left	] || input.KeyboardCurrent.KeyState['A'];
		controllerPlayer[0].Right					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Right	] || input.KeyboardCurrent.KeyState['D'];
		controllerPlayer[0].Turbo					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_RControl] || input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Control] || input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_LShift] || input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Shift];
	}
	else if(controllerPlayer.size() > 1) {
		controllerPlayer[0].Forward					= input.KeyboardCurrent.KeyState['W'];
		controllerPlayer[0].Back					= input.KeyboardCurrent.KeyState['S'];
		controllerPlayer[0].Left					= input.KeyboardCurrent.KeyState['A'];
		controllerPlayer[0].Right					= input.KeyboardCurrent.KeyState['D'];
		controllerPlayer[0].Turbo					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_LShift] || input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Shift];

		controllerPlayer[1].Forward					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Up		];
		controllerPlayer[1].Back					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Down	];
		controllerPlayer[1].Left					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Left	];
		controllerPlayer[1].Right					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Right	];
		controllerPlayer[1].Turbo					= input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_RControl] || input.KeyboardCurrent.KeyState[::gpk::SYSTEM_KEY_Control];
	}

	::ghg::solarSystemUpdate(app.Game, (false == inGame) ? 0 : lastTimeSeconds, *inputState, systemEventsNew);
	for(::gpk::u2_t iShip = 0; iShip < app.Game.ShipState.SpaceshipManager.ShipOrbiterActionQueue.size(); ++iShip)
		if(iShip < app.Game.PlayState.Constants.Players) {
			if(app.Game.ShipState.SpaceshipManager.ShipOrbiterActionQueue[iShip]) {
				::gpk::apod<::gpk::SHIP_ACTION> & actionQueue = *app.Game.ShipState.SpaceshipManager.ShipOrbiterActionQueue[iShip];
				for(::gpk::u2_t iEvent = 0; iEvent < actionQueue.size(); ++iEvent)
					if(actionQueue[iEvent] == ::gpk::SHIP_ACTION_Spawn) {
						app.Save(::ghg::SAVE_MODE_STAGE);
						actionQueue[iEvent] = (::gpk::SHIP_ACTION)-1;
					}
			}
		}
	//::ghg::overlayUpdate(app.Overlay, app.World.PlayState.Stage, app.World.ShipState.ShipCores.size() ? app.World.ShipState.ShipCores[0].Score : 0, app.World.PlayState.TimeWorld);
	// Galaxy3l
	app.ActiveState					= (::ghg::APP_STATE)::ghg::guiUpdate(app, systemEventsNew);
	rtrn 0;
}

::gpk::err_t					ghg::galaxyHellDraw				(::ghg::SGalaxyHellApp & app, ::gpk::n2u1_t renderTargetSize) {
	if(app.ActiveState < 2)
		rtrn 0;

	::gpk::pobj<::ghg::TRenderTarget>		target	= {};
	{
		::std::lock_guard			rtLock(app.RenderTargetLockPool);
		if(app.RenderTargetPool.size()) {
			target					= app.RenderTargetPool[0];
			app.RenderTargetPool.remove_unordered(0);
		}
	}
	if(!target) {
		::std::lock_guard			rtLock(app.RenderTargetLockQueue);
		if(app.RenderTargetQueue.size() > 1) {
			target					= app.RenderTargetQueue[0];
			app.RenderTargetQueue.remove_unordered(0);
		}
	}

	target->resize(renderTargetSize.u2_t(), {0, 0, 0, 1}, 0xFFFFFFFFU);

	::gpk::g8bgra							targetPixels			= target->Color.View;
	::gpk::grid<::gpk::u2_t>									depthBuffer				= target->DepthStencil.View;
	switch(app.ActiveState) {
	dflt					: 
	case APP_STATE_Play		: 
		::ghg::solarSystemDraw(app.Game, app.Game.DrawCache, app.Game.LockUpdate);
		::gpk::pobj<::ghg::TRenderTarget>		sourceRT	= {};
		sourceRT								= app.Game.DrawCache.RenderTarget;
		if(!sourceRT)
			break;

		::gpk::g8bgra			cameraView			= sourceRT->Color.View;
		::gpk::n2s1_t						cameraViewMetrics	= cameraView.metrics().s1_t();
		::gpk::grid_copy(targetPixels, cameraView, ::gpk::n2<::gpk::u2_t>
				{ (targetPixels.metrics().x >> 1) - (cameraView.metrics().x >> 1)
				, (targetPixels.metrics().y >> 1) - (cameraView.metrics().y >> 1)
				}
			);

		cnst ::gpk::n2s1_t		targetCenter		= targetPixels.metrics().s1_t() / 2;
		cnst ::gpk::n2s1_t		cameraCenter		= cameraView.metrics().s1_t() / 2;
		::gpk::n2s1_t				cornerTopLeft		= targetCenter + ::gpk::n2s1_t{::gpk::s1_t(-cameraCenter.x), ::gpk::s1_t(-cameraCenter.y)};
		::gpk::n2s1_t				cornerTopRight		= targetCenter + ::gpk::n2s1_t{::gpk::s1_t( cameraCenter.x), ::gpk::s1_t(-cameraCenter.y)};
		::gpk::n2s1_t				cornerBottomLeft	= targetCenter + ::gpk::n2s1_t{::gpk::s1_t(-cameraCenter.x), ::gpk::s1_t( cameraCenter.y)};
		::gpk::n2s1_t				cornerBottomRight	= targetCenter + ::gpk::n2s1_t{::gpk::s1_t( cameraCenter.x), ::gpk::s1_t( cameraCenter.y)};

		cornerTopLeft		.InPlaceClamp({}, {(::gpk::s1_t)(targetPixels.metrics().x - 1), (::gpk::s1_t)(targetPixels.metrics().y - 1)});
		cornerTopRight		.InPlaceClamp({}, {(::gpk::s1_t)(targetPixels.metrics().x - 1), (::gpk::s1_t)(targetPixels.metrics().y - 1)});
		cornerBottomLeft	.InPlaceClamp({}, {(::gpk::s1_t)(targetPixels.metrics().x - 1), (::gpk::s1_t)(targetPixels.metrics().y - 1)});
		cornerBottomRight	.InPlaceClamp({}, {(::gpk::s1_t)(targetPixels.metrics().x - 1), (::gpk::s1_t)(targetPixels.metrics().y - 1)});

		::gpk::drawLine(targetPixels, ::gpk::line2i16{cornerTopLeft		, cornerTopRight	}, ::gpk::DARKGRAY);
		::gpk::drawLine(targetPixels, ::gpk::line2i16{cornerTopLeft		, cornerBottomLeft	}, ::gpk::DARKGRAY);
		::gpk::drawLine(targetPixels, ::gpk::line2i16{cornerTopRight	, cornerBottomRight	}, ::gpk::GRAY * 1.1);
		::gpk::drawLine(targetPixels, ::gpk::line2i16{cornerBottomLeft	, cornerBottomRight	}, ::gpk::GRAY * 1.1);

		//::ghg::overlayDraw(app.Overlay, app.World.DrawCache, app.World.PlayState.TimeWorld, depthBuffer, targetPixels);
		break;
	}

	{
		::std::lock_guard							lockUpdate			(app.Game.LockUpdate);
		::gpk::guiDraw(*app.DialogPerState[app.ActiveState].GUI, targetPixels);
	}
	if(app.ActiveState != ::ghg::APP_STATE_Play) {
		::std::lock_guard							lockUpdate			(app.Game.LockUpdate);
		::gpk::guiDraw(*app.DialogDesktop.GUI, targetPixels);
	}
	for(::gpk::u2_t iPlayer = 0; iPlayer < app.UIPlay.PlayerUI.size(); ++iPlayer) {
		::std::lock_guard							lockUpdate			(app.Game.LockUpdate);
		::gpk::guiDraw((app.ActiveState == ::ghg::APP_STATE_Play)
			? *app.UIPlay.PlayerUI[iPlayer].DialogPlay.GUI
			: *app.UIPlay.PlayerUI[iPlayer].DialogHome.GUI
			, targetPixels
		);
	}
	{
		::std::lock_guard			rtLock(app.RenderTargetLockQueue);
		app.RenderTargetQueue.push_back(target);
	}
	rtrn 0;
}

::gpk::err_t					ghg::listFilesSavegame		(::ghg::SGalaxyHellApp & app, cnst ::gpk::vcsc_t & saveGameFolder, ::gpk::aobj<::gpk::vcsc_t> & savegameFilenames) {
	::gpk::aobj<::gpk::apod<sc_t>>	fileNames;
	ef_if(failed(::gpk::pathList(saveGameFolder, fileNames, app.ExtensionSave)), "%s", saveGameFolder.begin());

	::gpk::aobj<::gpk::vcsc_t>				pathFileNames;
	for(::gpk::u2_t iFile = 0; iFile < fileNames.size(); ++iFile)
		pathFileNames.push_back(fileNames[iFile]);

	::gpk::aobj<::gpk::vcsc_t>				pathFileNamesSaveAuto;
	::gpk::aobj<::gpk::vcsc_t>				pathFileNamesSaveUser;
	::gpk::aobj<::gpk::vcsc_t>				pathFileNamesSaveStage;
	::gpk::filterPostfix(pathFileNames, app.ExtensionSaveAuto	, pathFileNamesSaveAuto);
	::gpk::filterPostfix(pathFileNames, app.ExtensionSaveUser	, pathFileNamesSaveUser);
	::gpk::filterPostfix(pathFileNames, app.ExtensionSaveStage	, pathFileNamesSaveStage);
		
	for(::gpk::u2_t iPath = 0; iPath < pathFileNamesSaveAuto .size(); ++iPath) savegameFilenames.push_back(::gpk::label(pathFileNamesSaveAuto [iPath]));
	for(::gpk::u2_t iPath = 0; iPath < pathFileNamesSaveUser .size(); ++iPath) savegameFilenames.push_back(::gpk::label(pathFileNamesSaveUser [iPath]));
	for(::gpk::u2_t iPath = 0; iPath < pathFileNamesSaveStage.size(); ++iPath) savegameFilenames.push_back(::gpk::label(pathFileNamesSaveStage[iPath]));
	rtrn 0;
}

::gpk::err_t					ghg::listFilesProfile		(::ghg::SGalaxyHellApp & app, cnst ::gpk::vcsc_t & saveGameFolder, ::gpk::aobj<::gpk::vcsc_t> & savegameFilenames) {
	::gpk::aobj<::gpk::apod<sc_t>>	fileNames;
	ef_if(failed(::gpk::pathList(saveGameFolder, fileNames, app.ExtensionProfile)), "%s", saveGameFolder.begin());

	::gpk::aobj<::gpk::vcsc_t>				pathFileNames;
	for(::gpk::u2_t iFile = 0; iFile < fileNames.size(); ++iFile)
		savegameFilenames.push_back(::gpk::label(::gpk::vcsc_t{fileNames[iFile]}));
	rtrn 0;
}