#include "gpk_framework.h"
#include "gpk_gui.h"

#include <mutex>

#ifndef APPLICATION_H_23627
#define APPLICATION_H_23627

nmsp gme // I'm gonna use a different namespace in order to test a few things about the macros.
{
	stct SApplication {
		::gpk::SFramework				Framework;
		::gpk::pobj<::gpk::rtbgra8d32>	Offscreen		= {};
		::gpk::aobj<::gpk::img8bgra>	PNGImages		= {};

		::gpk::cid_t					IdExit			= -1;

		::std::mutex					LockGUI;
		::std::mutex					LockRender;

										SApplication	(::gpk::SRuntimeValues& runtimeValues)	: Framework(runtimeValues)		{}
	};
} // namespace

#endif // APPLICATION_H_23627
