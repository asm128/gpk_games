#include "gpk_framework.h"
#if defined(GPK_WINDOWS)
#include "gpk_xaudio2.h"
#endif

#include "gpk_galaxy_hell_app.h"

//#include "gpk_udp_client_app.h"

#ifndef CED_DEMO_08_H_298837492837
#define CED_DEMO_08_H_298837492837

stct SApplication {
	::gpk::SFramework		Framework;

	::std::mutex			LockGUI;
	::std::mutex			LockRender;
#if defined(GPK_WINDOWS)

	::gpk::AUDIO_STATE		AudioState;
#endif

	::ghg::SGalaxyHellApp	GalaxyHellApp;
#if defined(GPK_WINDOWS)

	HDC						DrawingContext		= {};
	HGLRC					GLRenderContext	= {}; 
#endif
 
	//::gpk::SClient		Client;

							SApplication		(::gpk::SRuntimeValues & runtimeValues)	: Framework(runtimeValues)		{ GalaxyHellApp.Game.ShipState.Engine.Scene->Graphics.create(); }
};

#endif // CED_DEMO_08_H_298837492837
