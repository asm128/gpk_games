#include "galaxy_hell_win32.h"

#include "gpk_png.h"
#include "gpk_grid_copy.h"
#include "gpk_raster_lh.h"
#include "gpk_system_key.h"

#include <time.h>
#if defined(GPK_WINDOWS)
#include <direct.h>
#endif

//#include <joystickapi.h>

//#define GPK_AVOID_LOCAL_APPLICATION_MODULE_MODEL_EXECUTABLE_RUNTIME
#include "gpk_app_impl.h"

//#define USE_STEAM_CLIENT
//#define STEAM_CEG
#if defined(USE_STEAM_CLIENT)
#include "steam/steam_api.h"
#include "steam/isteamuserstats.h"
#include "steam/isteamremotestorage.h"
#include "steam/isteammatchmaking.h"
#include "steam/steam_gameserver.h"

#if defined(STEAM_CEG)
// Steam DRM header file
#include "cegclient.h"
#else
#define Steamworks_InitCEGLibrary() (true)
#define Steamworks_TermCEGLibrary()
#define Steamworks_TestSecret()
#define Steamworks_SelfCheck()
#endif
#endif

GPK_DEFINE_APPLICATION_ENTRY_POINT(::SApplication, "Galaxy Hell v0.4");

sttc	::gpk::err_t	processScreenEvent		(::SApplication & /*app*/, cnst ::gpk::SEventView<::gpk::EVENT_SCREEN> & screenEvent) { 
	switch(screenEvent.Type) {
	dflt: break;
	case ::gpk::EVENT_SCREEN_Create:
//#if !defined(DISABLE_D3D11)
//		gpk_necs(app.D3DApp.Initialize(app.Framework.RootWindow.PlatformDetail.WindowHandle, app.Engine.Scene->Graphics));
//#endif
	case ::gpk::EVENT_SCREEN_Resize: 
		//gpk_necs(::updateSizeDependentResources(app));
		break;
	}
	rtrn 0;
}

sttc	::gpk::err_t	processKeyboardEvent	(::SApplication & app, cnst ::gpk::SEventView<::gpk::EVENT_KEYBOARD> & screenEvent) { 
	switch(screenEvent.Type) {
	dflt: break;
	case ::gpk::EVENT_KEYBOARD_SysDown:
		switch(screenEvent.Data[0]) {
		case ::gpk::SYSTEM_KEY_Enter:
			gpk_necs(::gpk::fullScreenToggle(app.Framework.RootWindow));
			break;
		}
		break;
	}
	rtrn 0;
}

sttc	::gpk::err_t	processSystemEvent	(::SApplication & app, cnst ::gpk::SEventSystem & sysEvent) { 
	switch(sysEvent.Type) {
	dflt: break;
	case ::gpk::SYSTEM_EVENT_Screen		: gpk_necs(::gpk::eventExtractAndHandle<::gpk::EVENT_SCREEN  >(sysEvent, [&app](cnst ::gpk::SScreenEventView & screenEvent) { rtrn ::processScreenEvent  (app, screenEvent); })); break;
	case ::gpk::SYSTEM_EVENT_Keyboard	: gpk_necs(::gpk::eventExtractAndHandle<::gpk::EVENT_KEYBOARD>(sysEvent, [&app](cnst ::gpk::SEventView<::gpk::EVENT_KEYBOARD> & screenEvent) { rtrn ::processKeyboardEvent(app, screenEvent); })); break;
	}
	rtrn 0;
}

::gpk::err_t			cleanup				(::SApplication & app)						{ 
	::gpk::SFramework			& framework			= app.Framework;
	::gpk::SWindow				& mainWindow		= framework.RootWindow;
	::ghg::galaxyHellUpdate(app.GalaxyHellApp, framework.FrameInfo.Seconds.LastFrame, framework.RootWindow.Input, mainWindow.EventQueue);
#if defined(GPK_WINDOWS)
	app.AudioState.CleanupAudio(); 

	// --- when the rendering context is no longer needed ...   
 	// make the rendering context not current  
	if(app.GLRenderContext) {
		wglMakeCurrent		(NULL, NULL) ; 
		wglDeleteContext	(app.GLRenderContext);	// delete the rendering context  
	}
#endif
#ifdef USE_STEAM_CLIENT
	SteamAPI_Shutdown();
	Steamworks_TermCEGLibrary();
#endif
	//::gpk::clientDisconnect(app.Client);
	//::gpk::tcpipShutdown();
	rtrn ::gpk::mainWindowDestroy(app.Framework.RootWindow); 
}

#ifdef USE_STEAM_CLIENT
//-----------------------------------------------------------------------------
// Purpose: callback hook for debug text emitted from the Steam API
//-----------------------------------------------------------------------------
extern "C" void __cdecl SteamAPIDebugTextHook( ::gpk::s2_t nSeverity, cnst sc_t *pchDebugText ) {
	// if you're running in the debugger, only warnings (nSeverity >= 1) will be sent
	// if you add -debug_steamapi to the command-line, a lot of extra informational messages will also be sent
	error_printf("%s", pchDebugText );
	if ( nSeverity >= 1 ) {
		::gpk::s2_t x = 3;	// place to set a breakpoint for catching API errors
		(void)x;
	}
}

// Extracts some feature from the command line
::gpk::b8_t ParseCommandLine( cnst sc_t *pchCmdLine, cnst sc_t **ppchServerAddress, cnst sc_t **ppchLobbyID ) {
	// Look for the +connect ipaddress:port parameter in the command line, Steam will pass this when a user has used the Steam Server browser to find a server for our game and is trying to join it. 
	cnst sc_t *pchConnectParam = "+connect ";
	cnst sc_t *pchConnect = strstr( pchCmdLine, pchConnectParam );
	*ppchServerAddress = NULL;
	if ( pchConnect && strlen( pchCmdLine ) > (pchConnect - pchCmdLine) + strlen( pchConnectParam ) )
		*ppchServerAddress = pchCmdLine + ( pchConnect - pchCmdLine ) + strlen( pchConnectParam );	// Address should be right after the +connect

	// look for +connect_lobby lobbyid paramter on the command line. Steam will pass this in if a user taken up an invite to a lobby
	cnst sc_t *pchConnectLobbyParam = "+connect_lobby ";
	cnst sc_t *pchConnectLobby = strstr( pchCmdLine, pchConnectLobbyParam );
	*ppchLobbyID = NULL;
	if ( pchConnectLobby && strlen( pchCmdLine ) > (pchConnectLobby - pchCmdLine) + strlen( pchConnectLobbyParam ) )
		*ppchLobbyID = pchCmdLine + ( pchConnectLobby - pchCmdLine ) + strlen( pchConnectLobbyParam );	// lobby ID should be right after the +connect_lobby

	rtrn *ppchServerAddress || *ppchLobbyID;
}
#endif

::gpk::err_t			setup				(::SApplication & app)						{
#ifdef USE_STEAM_CLIENT
	// if Steam is not running or the game wasn't started through Steam, SteamAPI_RestartAppIfNecessary starts the local Steam client and also launches this game again.
	// Once you get a public Steam AppID assigned for this game, you need to replace k_uAppIdInvalid with it and removed steam_appid.txt from the game depot.
	ree_if(SteamAPI_RestartAppIfNecessary( k_uAppIdInvalid ), "%s", "");
	ree_if(!Steamworks_InitCEGLibrary(), "%s", "Steamworks_InitCEGLibrary() failed\n" );	// Init Steam CEG

	// Initialize SteamAPI, if this fails we bail out since we depend on Steam for lots of stuff.
	// You don't necessarily have to if you write your code to check whether all the Steam interfaces are NULL before using them and provide alternate paths when they are unavailable.
	// This will also load the in-game steam overlay dll into your process. That dll is normally injected by steam when it launches games, but by calling this you cause it to always load, even when not launched via steam.
	ree_if(!SteamAPI_Init(), "%s", "SteamAPI_Init() failed\n");
	SteamClient()->SetWarningMessageHook( &SteamAPIDebugTextHook );	// set our debug handler
	ree_if(!SteamUser()->BLoggedOn(), "%s", "Steam user is not logged in\n");	// Ensure that the user has logged into Steam. This will always return true if the game is launched from Steam, but if Steam is at the login prompt when you run your game from the debugger, it will return false.

	cnst sc_t *pchServerAddress = 0, *pchLobbyID = 0;
	if ( !ParseCommandLine( app.Framework.RuntimeValues.PlatformDetail.EntryPointArgsWin.lpCmdLine, &pchServerAddress, &pchLobbyID ) ) {
		// no connect string on process command line. If app was launched via a Steam URL, the extra command line parameters in that URL get be retrieved with GetLaunchCommandLine. 
		// This way an attacker can't put malicious parameters in the process command line which might allow much more functionality then indented.
		sc_t szCommandLine[1024] = {};
		if ( SteamApps()->GetLaunchCommandLine( szCommandLine, sizeof( szCommandLine ) ) > 0 )
			ParseCommandLine( szCommandLine, &pchServerAddress, &pchLobbyID );
	}

	Steamworks_SelfCheck();	// do a DRM self check
	ree_if(!SteamInput()->Init( false ), "%s", "SteamInput()->Init failed.\n" );

	sc_t rgchCWD[1024] = {};
	if (!_getcwd(rgchCWD, sizeof(rgchCWD)))
		strcpy_s( rgchCWD, "." );

	sc_t rgchFullPath[1024] = {};
#if defined(GPK_WINDOWS)
	sprintf_s(rgchFullPath, "%s/%s", rgchCWD, "steam_input_manifest.vdf" );
#elif defined(GPK_OSX)
	_snprintf( rgchFullPath, sizeof( rgchFullPath ), "%s/steamworksexample.app/Contents/Resources/%s", rgchCWD, "steam_input_manifest.vdf" );	// hack for now, because we do not have utility functions available for finding the resource path alternatively we could disable the SteamController init on OS X
#else
	_snprintf( rgchFullPath, sizeof( rgchFullPath ), "%s/%s", rgchCWD, "steam_input_manifest.vdf" );
#endif
	SteamInput()->SetInputActionManifestFilePath( rgchFullPath );

#endif // USE_STEAM_CLIENT

	//gpk_necall(::gpk::tcpipInitialize(), "Failed to initialize network subsystem: '%s'.", "Unknown error");

	::gpk::SFramework			& framework			= app.Framework;
	::gpk::SWindow				& mainWindow		= framework.RootWindow;

	mainWindow.Size			= {1280, 720};

	es_if(::gpk::failed(::gpk::mainWindowCreate(mainWindow, framework.RuntimeValues.PlatformDetail, mainWindow.Input)));
	gpk_necs(mainWindow.EventQueue.for_each([&app](cnst ::gpk::pobj<::gpk::SEventSystem> & sysEvent) { rtrn ::processSystemEvent(app, *sysEvent); }));

	srand((::gpk::u2_t)time(0));

	::ghg::SGalaxyHellDrawCache	& drawCache			= app.GalaxyHellApp.Game.DrawCache;
	::gpk::resize(4096 * 1024, drawCache.PixelCoords, drawCache.PixelVertexWeights, drawCache.LightColorsModel, drawCache.LightColorsWorld, drawCache.LightPointsModel, drawCache.LightPointsWorld);
#if defined(GPK_WINDOWS)

	app.AudioState.InitAudio();
	app.AudioState.PrepareAudio("./../gpk_data/sounds/thrust.wav");
#endif

	//app.Client.AddressConnect	= {};
	//::gpk::tcpipAddress(9898, 0, ::gpk::TRANSPORT_PROTOCOL_UDP, app.Client.AddressConnect);	// If loading the remote IP from the json fails, we fall back to the local address.
	//app.Client.AddressConnect.IP[0] = 192;
	//app.Client.AddressConnect.IP[1] = 168;
	//app.Client.AddressConnect.IP[2] = 0;
	//app.Client.AddressConnect.IP[3] = 188;
	//::gpk::clientConnect(app.Client);

	//joySetThreshold(JOYSTICKID1, 1);
	//joySetThreshold(JOYSTICKID2, 1);
	//joySetCapture(framework.RootWindow.PlatformDetail.WindowHandle, JOYSTICKID1, 10, 0);
	//joySetCapture(framework.RootWindow.PlatformDetail.WindowHandle, JOYSTICKID2, 10, 0);

	framework.RootWindow.Input->JoystickCurrent.resize(4, {});
	//for(uint32_t i = 0; i < 4; ++i) 
	//	app.GamePad.Resume();
#if defined(GPK_WINDOWS)


	// create a rendering context  
	app.DrawingContext		= GetDC(framework.RootWindow.PlatformDetail.WindowHandle);
	app.GLRenderContext		= wglCreateContext(app.DrawingContext); 
 
	// make it the calling thread's current rendering context 
	wglMakeCurrent (app.DrawingContext, app.GLRenderContext);
#endif
 
	// call OpenGL APIs as desired ... 
 

	rtrn 0;
}

::gpk::err_t			update				(SApplication & app, ::gpk::b8_t exitSignal)	{
	rvis_if(::gpk::APPLICATION_STATE_EXIT, exitSignal);

	::gpk::SFramework			& framework			= app.Framework;
	::gpk::SWindow				& mainWindow		= framework.RootWindow;
	//::gpk::STimer				timer;

	gpk_necs(mainWindow.EventQueue.for_each([&app](cnst ::gpk::pobj<::gpk::SEventSystem> & sysEvent) { rtrn ::processSystemEvent(app, *sysEvent); }));

	rvis_if(::gpk::APPLICATION_STATE_EXIT, 1 == ::ghg::galaxyHellUpdate(app.GalaxyHellApp, framework.FrameInfo.Seconds.LastFrame, mainWindow.Input, mainWindow.EventQueue));

	{
		::std::lock_guard			lockRTQueue	(app.GalaxyHellApp.RenderTargetLockQueue);
		if(app.GalaxyHellApp.RenderTargetQueue.size()) {
			::std::lock_guard			lockRTPool	(app.GalaxyHellApp.RenderTargetLockPool);

			app.GalaxyHellApp.RenderTargetPool.push_back(app.Framework.RootWindow.BackBuffer);
			app.Framework.RootWindow.BackBuffer		= app.GalaxyHellApp.RenderTargetQueue[app.GalaxyHellApp.RenderTargetQueue.size() - 1];
			app.GalaxyHellApp.RenderTargetQueue.pop_back();
			for(::gpk::u2_t iRT = 0; iRT < app.GalaxyHellApp.RenderTargetQueue.size(); ++iRT) {
				app.GalaxyHellApp.RenderTargetPool.push_back(app.GalaxyHellApp.RenderTargetQueue[iRT]);
			}
			app.GalaxyHellApp.RenderTargetQueue.clear();
		}
	}
#if defined(GPK_WINDOWS)
	app.AudioState.vListenerPos			= app.GalaxyHellApp.Game.ShipState.Scene.Global.Camera[app.GalaxyHellApp.Game.ShipState.Scene.Global.CameraMode].Position; 
	app.AudioState.listener.OrientTop	= {0, 1, 0}; 
	app.AudioState.listener.OrientFront	= {1, 0, 0};  
	
	if(app.GalaxyHellApp.Game.ShipState.SpaceshipManager.ShipCores.size())
		app.AudioState.vEmitterPos			= app.GalaxyHellApp.Game.ShipState.GetShipPosition(0);
	
	app.AudioState.vEmitterPos 			*= .03f;
	app.AudioState.vListenerPos			*= .03f;
	if(::ghg::CAMERA_MODE_SKY == app.GalaxyHellApp.Game.ShipState.Scene.Global.CameraMode) {
		app.AudioState.vEmitterPos .x		=  0;
		app.AudioState.vListenerPos.x		=  0;
	}

	app.AudioState.emitter.DopplerScaler	= 6.0f; //float(app.GalaxyHellApp.World.PlayState.TimeScale);
	app.AudioState.FrequencyRatio			= (::gpk::f2_t)app.GalaxyHellApp.Game.PlayState.SimulatedTime.Scale;

	if(app.GalaxyHellApp.ActiveState == ::ghg::APP_STATE_Play && false == app.GalaxyHellApp.Game.PlayState.GlobalState.Paused) {
		app.AudioState.PauseAudio(true);
		//app.GamePad.Resume();
	}
	else {
		app.AudioState.PauseAudio(false);
		//app.GamePad.Suspend();
	}

	app.AudioState.UpdateAudio(framework.FrameInfo.Seconds.LastFrame);// / (app.GalaxyHellApp.World.ShipState.Ships.size() - 1));
#endif
#if defined(USE_STEAM_CLIENT)
	SteamAPI_RunCallbacks();
#endif

	rvis_if(::gpk::APPLICATION_STATE_EXIT, ::gpk::APPLICATION_STATE_EXIT == ::gpk::updateFramework(app.Framework));

	//for(uint32_t i = 0; i < 4; ++i) {
	//	DirectX::GamePad::State padState = app.GamePad.GetState(i);
	//	if(false == padState.IsConnected())
	//		warning_printf("Pad %i not connected", i);
	//	if(padState.IsLeftThumbStickDown	()) { 
	//		framework.RootWindow.Input->JoystickCurrent[i].Deltas.y = -1; }
	//	if(padState.IsLeftThumbStickLeft	()) { 
	//		framework.RootWindow.Input->JoystickCurrent[i].Deltas.x = -1; }
	//	if(padState.IsLeftThumbStickUp		()) { 
	//		framework.RootWindow.Input->JoystickCurrent[i].Deltas.y = +1; }
	//	if(padState.IsLeftThumbStickRight	()) { 
	//		framework.RootWindow.Input->JoystickCurrent[i].Deltas.x = +1; }
	//}
	
	//const GLubyte *	glGetString(GL_EXTENSIONS);
	rtrn 0;
}

::gpk::err_t			draw					(SApplication & app) {
    /* rotate a triangle around */
    //glClear(GL_COLOR_BUFFER_BIT);
    //glBegin(GL_TRIANGLES);
    //glColor3f(1.0f, 0.0f, 0.0f);
    //glVertex2i(0,  1);
    //glColor3f(0.0f, 1.0f, 0.0f);
    //glVertex2i(-1, -1);
    //glColor3f(0.0f, 0.0f, 1.0f);
    //glVertex2i(1, -1);
    //glEnd();
    //glFlush();
	rtrn ::ghg::galaxyHellDraw(app.GalaxyHellApp, app.Framework.RootWindow.Size.u1_t());
}


//
