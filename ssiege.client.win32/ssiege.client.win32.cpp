// Tip: Hold Left ALT + SHIFT while tapping or holding the arrow keys in order to select multiple columns and write on them at once.
//		Also useful for copy & paste operations in which you need to copy a bunch of variable or function names and you can't afford the time of copying them one by one.
#include "ssiege.client.win32.h"
#include "gpk_sun.h"

#include "gpk_grid_copy.h"
#include "gpk_grid_scale.h"
#include "gpk_view_bit.h"
#include "gpk_matrix.h"
#include "gpk_png.h"

#include "gpk_app_impl.h"
#include "gpk_bitmap_target.h"

#if !defined(DISABLE_D3D11)
#include <DirectXColors.h>
#endif

GPK_DEFINE_APPLICATION_ENTRY_POINT(::SApplication, "SSiege Client v0.1");

sttc	::gpk::err_t	loadNetworkConfig	(cnst ::gpk::SJSONReader & jsonConfig, ::gpk::vcst_t & remote_ip, ::gpk::vcst_t & remote_port) {
	::gpk::err_t				appNodeIndex;
	gpk_necs(appNodeIndex = ::gpk::jsonExpressionResolve(::gpk::vcs{"application.test_udp_client"}, jsonConfig, 0));
	rtrn ::gpk::loadClientConfig(jsonConfig, appNodeIndex, remote_ip, remote_port);
}

// --- Cleanup application resources.
::gpk::err_t			cleanup				(::SApplication & app)											{
	::gpk::SFramework			& framework			= app.Framework;
	::gpk::SWindow				& mainWindow		= framework.RootWindow;
	ws_if_failed(::ssg::ssiegeUpdate(app.SSiegeApp, 0, mainWindow.Input, mainWindow.EventQueue, {}));
#if !defined(DISABLE_D3D11)
	app.D3DApp.Shutdown();
#endif

	ws_if_failed(::gpk::clientDisconnect(app.Client.SocketClient));
	ws_if_failed(::gpk::mainWindowDestroy(mainWindow));
	ws_if_failed(::ssg::ssiegeUpdate(app.SSiegeApp, 0, mainWindow.Input, mainWindow.EventQueue, {}));
	ws_if_failed(::gpk::tcpipShutdown());
	rtrn 0;
}

sttc	::gpk::err_t	updateSizeDependentResources(::SApplication & app)											{
	::gpk::SWindow				& mainWindow		= app.Framework.RootWindow;
	cnst ::gpk::n2u1_t			newSize				= mainWindow.Size;
#if !defined(DISABLE_D3D11)
	mainWindow.BackBuffer	= {};
	gpk_necs(app.D3DApp.SetWindowSize(newSize));
#else
	gpk_necs(mainWindow.BackBuffer->resize(newSize, ::gpk::bgra{0, 0, 0, 0}, 0xFFFFFFFF));
#endif
	mainWindow.Resized		= false;
	rtrn 0;
}

sttc	::gpk::err_t	processScreenEvent	(::SApplication & app, cnst ::gpk::SEventView<::gpk::EVENT_SCREEN> & screenEvent) { 
	switch(screenEvent.Type) {
	dflt: break;
	case ::gpk::EVENT_SCREEN_Create:
#if !defined(DISABLE_D3D11)
		gpk_necs(app.D3DApp.Initialize(app.Framework.RootWindow.PlatformDetail.WindowHandle, app.SSiegeApp.Game.Engine.Scene->Graphics));
#endif
	case ::gpk::EVENT_SCREEN_Resize: 
		gpk_necs(::updateSizeDependentResources(app));
		break;
	}
	rtrn 0;
}

sttc	::gpk::err_t	processSystemEvent	(::SApplication & app, cnst ::gpk::SEventSystem & sysEvent) { 
	switch(sysEvent.Type) {
	dflt: break;
	case ::gpk::SYSTEM_EVENT_Screen	: rtrn ::gpk::eventExtractAndHandle<::gpk::EVENT_SCREEN		>(sysEvent, [&app](cnst ::gpk::SEventView<::gpk::EVENT_SCREEN		> & screenEvent) { rtrn processScreenEvent(app, screenEvent); });
	case ::gpk::SYSTEM_EVENT_GUI	: rtrn ::gpk::eventExtractAndHandle<::gpk::EVENT_GUI_CONTROL	>(sysEvent, [&app](cnst ::gpk::SEventView<::gpk::EVENT_GUI_CONTROL	> & screenEvent) { rtrn processGUIEvent	(app.Client, *app.Framework.GUI, screenEvent); });
	}
	rtrn 0;
}

::gpk::err_t			setup				(::SApplication& app)											{
#if !defined(DISABLE_D3D11)
	CoInitializeEx(nullptr, COINIT_MULTITHREADED);
#endif
	::gpk::SFramework			& framework			= app.Framework;
	::gpk::SWindow				& mainWindow		= framework.RootWindow;
	mainWindow.Size			= {1280, 720};
	gpk_necs(::gpk::mainWindowCreate(mainWindow, framework.RuntimeValues.PlatformDetail, mainWindow.Input));	// create platform widnow

	::gpk::SGUI					& gui				= *framework.GUI;
	gpk_necs(::gpk::setupGUI(app.Client.UI, gui));

	gpk_necs(::gpk::tcpipInitialize());
	ws_if_failed(::loadNetworkConfig(framework.JSONConfig.Reader, app.Client.RemoteIp, app.Client.RemotePort));
	es_if_failed(::gpk::clientConnect(app.Client, *framework.GUI));	// Preemptively try to connect to the gate server. 

	rtrn 0;
}

::gpk::err_t			update				(::SApplication & app, ::gpk::b8_t systemRequestedExit)					{
	::gpk::SFramework			& framework			= app.Framework;
	::gpk::SWindow				& mainWindow		= app.Framework.RootWindow;
	::gpk::SGUI					& gui				= *framework.GUI;

	::gpk::b8_t						systemExit			= false;

	gpk::TQueueSystemEvent		eventsToProcess		= mainWindow.EventQueue;
	gpk_necs(eventsToProcess.append(gui.Controls.EventQueue));
	gpk_necs(eventsToProcess.for_each([&app, &systemExit](cnst ::gpk::pobj<::gpk::SEventSystem> & sysEvent) { 
		::gpk::err_t				result; 
		gpk_necs(result = ::processSystemEvent(app, *sysEvent)); 
		if(result == 1) 
			systemExit				= true; 
		rtrn result;
	}));

	rvi_if(::gpk::APPLICATION_STATE_EXIT, systemExit || systemRequestedExit, "%s || %s", ::gpk::bool2char(systemExit), ::gpk::bool2char(systemRequestedExit));

	::gpk::SFrameInfo			& frameInfo			= framework.FrameInfo;
	{	
		::gpk::STimer				timer				= {};
		rvis_if(::gpk::APPLICATION_STATE_EXIT, ::ssg::APP_STATE_Quit == ::ssg::ssiegeClientUpdate(app.SSiegeApp, frameInfo.Seconds.LastFrame, mainWindow.Input, mainWindow.EventQueue));
		timer.Frame();
		//info_printf("Update engine in %f seconds", timer.LastTimeSeconds);
	}

	::gpk::pau8					payloadCache;
	app.SSiegeApp.EventsToSend.for_each([&app, &payloadCache](::gpk::pobj<::ssg::EventSSiege> & ev){
		payloadCache.create();
		gpk_necs(ev->Save(*payloadCache));
		app.Client.QueueToSend.push_back(payloadCache);
 		rtrn 0;
	});
	app.SSiegeApp.EventsToSend.clear();

	::gpk::s2_t						clientResult;
	gpk_necs(clientResult = ::gpk::clientUpdate(app.Client, gui));
	rvi_if(::gpk::APPLICATION_STATE_EXIT, clientResult > 0, "User requested close (%i). Terminating execution.", clientResult);

	app.Client.QueueReceived.for_each([&app](::gpk::pobj<::gpk::SMessage> & udp){
		if(udp && udp->Payload.size()) {
			::gpk::pobj<::ssg::EventSSiege>	eventReceived;
			::gpk::vcu0_t							inputBytes			= udp->Payload;
			es_if_failed(eventReceived->Load(inputBytes)); 
			app.SSiegeApp.EventsReceived.push_back(eventReceived);
		}
	});

#if !defined(DISABLE_D3D11)
	if(app.SSiegeApp.ActiveState >= ::ssg::APP_STATE_Welcome && app.D3DApp.Scene.IndexBuffer.size() < app.SSiegeApp.Game.Engine.Scene->Graphics->Meshes.size() || !app.D3DApp.GUIStuff.IndexBuffer) {
		//gpk_necs(app.D3DApp.CreateDeviceDependentEngineResources(app.D3DApp.DeviceResources->GetD3DDevice(), *app.D1.Game.Engine.Scene->Graphics));
		gpk_necs(app.D3DApp.CreateDeviceResources(*app.SSiegeApp.Game.Engine.Scene->Graphics));
	}
	app.D3DApp.Text.Update(frameInfo.Seconds.LastFrame, frameInfo.Seconds.Total, (::gpk::u2_t)frameInfo.FrameMeter.FramesPerSecond);
#endif

	//-----------------------------
#if defined(GPK_WINDOWS)
	::gpk::STimer				& timer					= app.Framework.Timer;
	sc_t						buffer	[256]			= {};
	sprintf_s(buffer, "[%u x %u]. FPS: %g. Last frame seconds: %g.", mainWindow.Size.x, mainWindow.Size.y, 1 / timer.LastTimeSeconds, timer.LastTimeSeconds);
	::HWND						windowHandle			= mainWindow.PlatformDetail.WindowHandle;
	SetWindowTextA(windowHandle, buffer);
#endif
	
	rtrn ::gpk::updateFramework(framework);
}

::gpk::err_t			draw					(::SApplication& app)											{	// --- This function will draw some coloured symbols in each cell of the ASCII screen.
	cnst ::gpk::n3f2_t			sunlightPos				= {}; //::gpk::calcSunPosition();
	//const double				sunlightFactor			= .1;//:::gpk::calcSunlightFactor(app.SSiegeApp.World.WorldState.DaylightRatioExtra, app.SSiegeApp.World.WorldState.DaylightOffsetMinutes);
	cnst ::gpk::rgbaf			clearColor				= ::gpk::DARKBLUE * .0625;//::gpk::interpolate_linear(::gpk::DARKBLUE * .25, ::gpk::LIGHTBLUE * 1.1, sunlightFactor);

#if !defined(DISABLE_D3D11) 
	memset(app.D3DApp.GUIStuff.RenderTarget.begin(), 0, app.D3DApp.GUIStuff.RenderTarget.byte_count());
	
	gpk_necs(::gpk::guiDraw(*app.SSiegeApp.GUI, app.D3DApp.GUIStuff.RenderTarget));

	app.D3DApp.Scene.ConstantBufferScene.Time	= (::gpk::f2_t)app.Framework.FrameInfo.Seconds.Total;

	cnst ::gpk::SCamera		& cameraSelected		= app.SSiegeApp.Game.Camera;
	cnst ::gpk::SEngineScene	& engineScene			= *app.SSiegeApp.Game.Engine.Scene;
	gpk_necs(::gpk::d3dAppDraw(app.D3DApp, engineScene, clearColor, sunlightPos, cameraSelected.Position, cameraSelected.Target, cameraSelected.NearFar));
#else 
	::gpk::SFramework			& framework				= app.Framework;
	::gpk::prtbgra8d32			backBuffer				= framework.RootWindow.BackBuffer;
	backBuffer->resize(framework.RootWindow.BackBuffer->Color.metrics(), clearColor, (::gpk::u2_t)-1);
	gpk_necs(::ssg::ssiegeDraw(app.SSiegeApp, *backBuffer, false));
	memcpy(framework.RootWindow.BackBuffer->Color.View.begin(), backBuffer->Color.View.begin(), backBuffer->Color.View.byte_count());
	//::gpk::grid_mirror_y(framework.RootWindow.BackBuffer->Color.View, backBuffer->Color.View);
	//framework.RootWindow.BackBuffer		= backBuffer;
#endif
	rtrn 0;
}
