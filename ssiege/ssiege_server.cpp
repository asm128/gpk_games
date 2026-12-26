#include "ssiege_server.h"
#include "ssiege_event_args.h"

usng ::gpk::get_value_namep, ::gpk::get_enum_namep, ::gpk::failed;
GPK_USING_TYPEINT();

::gpk::err_t	ssg::ssiegeServerUpdate		(::ssg::SSiegeServer & app, ::gpk::f3_t lastTimeSeconds, cnst ::gpk::pobj<::gpk::SInput> & inputState, ::gpk::vpobj<::gpk::SEventSystem> systemEvents) { 
	gpk_necs(app.EventQueue.append(app.EventsReceived));
	gpk_necs(::ssg::ssiegeUpdate(app, lastTimeSeconds, inputState, systemEvents, [&app](::gpk::pobj<::ssg::EventSSiege> & _eventToProcess, ::gpk::apobj<::ssg::EventSSiege> & outputEvents) {
		if(!_eventToProcess)
			rtrn false;

		cnst ::ssg::EventSSiege	& eventToProcess		= *_eventToProcess;
		info_printf("%s", ::gpk::get_value_namep(eventToProcess.Type));

		::gpk::err_t			result			= 0; 
		switch(eventToProcess.Type) {
		CASE_SSG_EVENT(result, app, WORLD_EVENT, outputEvents); 
		CASE_SSG_EVENT(result, app, WORLD_ADMIN, outputEvents); 
		CASE_SSG_EVENT(result, app, ACT_SAILING, outputEvents); 
		CASE_SSG_EVENT(result, app, ACTION_CHAR, outputEvents); 
		CASE_SSG_EVENT(result, app, ACT_ENGINES, outputEvents); 
		CASE_SSG_EVENT(result, app, ACT_AIRSHIP, outputEvents); 
		CASE_SSG_EVENT(result, app, ACT_WHEELED, outputEvents); 
		CASE_SSG_EVENT(result, app, CLIENT_ASKS, outputEvents); 
		CASE_SSG_EVENT(result, app, WORLD_SETUP, outputEvents); 
		CASE_SSG_EVENT(result, app, WORLD_VALUE, outputEvents); 		dflt: 
			gpk_warning_unhandled_event(eventToProcess); 
			break;
		}
		rtrn ::gpk::b8_t(result == 1);
	})); 
	rtrn 0; 
}

::gpk::err_t	ssg::handleACTION_CHAR		(::ssg::SSiegeServer & app, cnst ::ssg::EViewMe & gameEvent, ::gpk::apobj<::ssg::EventSSiege> & outputEvents) { 
	(void)outputEvents; (void)app; 
	cnst ::ssg::SArgsEvent	& eventArgs		= *(cnst ::ssg::SArgsEvent*)gameEvent.Data.begin();
	::ssg::printArgsEvent(eventArgs);
	switch(gameEvent.Type) { 
	dflt: gpk_warning_unhandled_event(gameEvent); break; 
	case ::ssg::ACTION_CHAR_Walk	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Turn	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Rush	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Hide	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Dash	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Jump	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Duck	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Warp	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Pick	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Grab	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Wear	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Use		: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Spawn	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Shoot	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Throw	: gpk_warning_not_implemented(gameEvent); break;
	case ::ssg::ACTION_CHAR_Sleep	: gpk_warning_not_implemented(gameEvent); break;
	} 
	rtrn 0; 
}

::gpk::err_t	ssg::handleWORLD_ADMIN		(::ssg::SSiegeServer & app, cnst ::ssg::EViewAdminWorld & gameEvent, ::gpk::apobj<::ssg::EventSSiege> & outputEvents) { 
	(void)outputEvents; (void)app; 
	cnst ::ssg::SArgsEvent	& eventArgs		= *(cnst ::ssg::SArgsEvent*)gameEvent.Data.begin();
	::ssg::printArgsEvent(eventArgs);
	switch(gameEvent.Type) { 
	dflt: gpk_warning_unhandled_event(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Create	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Rename	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Delete	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Locate	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Rotate	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Resize	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Reskin	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Relocate: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_ADMIN_Generate: gpk_warning_not_implemented(gameEvent); break; 
	} 
	rtrn 0; 
}

::gpk::err_t	ssg::handleWORLD_EVENT		(::ssg::SSiegeServer & app, cnst ::ssg::EViewWorld & gameEvent, ::gpk::apobj<::ssg::EventSSiege> & outputEvents) { 
	(void)outputEvents; (void)app; 
	cnst ::ssg::SArgsEvent	& eventArgs		= *(cnst ::ssg::SArgsEvent*)gameEvent.Data.begin();
	::ssg::printArgsEvent(eventArgs);
	switch(gameEvent.Type) { 
	dflt: gpk_warning_unhandled_event(gameEvent); break; 
	case ::ssg::WORLD_EVENT_Rain			: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_EVENT_Thunderstorm	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_EVENT_Earthquake		: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_EVENT_Tornado			: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_EVENT_Wave			: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_EVENT_Lightning		: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_EVENT_Wildfire		: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_EVENT_Flood			: gpk_warning_not_implemented(gameEvent); break; 
	} 
	rtrn 0; 
}

::gpk::err_t	ssg::handleCLIENT_ASKS		(::ssg::SSiegeServer & app, cnst ::ssg::EViewClient & gameEvent, ::gpk::apobj<::ssg::EventSSiege> & outputEvents) { 
	(void)outputEvents; (void)app; 
	switch(gameEvent.Type) { 
	dflt: gpk_warning_unhandled_event(gameEvent); break; 
	case ::ssg::CLIENT_ASKS_Join: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::CLIENT_ASKS_Quit: gpk_warning_not_implemented(gameEvent); break; 
	} 
	rtrn 0; 
}

::gpk::err_t	ssg::handleWORLD_SETUP		(::ssg::SSiegeServer & world, cnst ::ssg::EViewWorldSetup & gameEvent, ::gpk::apobj<::ssg::EventSSiege> & outputEvents) { 
	(void)outputEvents; (void)world; 
	switch(gameEvent.Type) { 
	dflt: gpk_warning_unhandled_event(gameEvent); break; 
	case ::ssg::WORLD_SETUP_Seed		: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_SETUP_MaxPlayers	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_SETUP_BlockSize	: gpk_warning_not_implemented(gameEvent); break; 
	}
	rtrn 0;
}

::gpk::err_t	ssg::handleWORLD_VALUE		(::ssg::SSiegeServer & world, cnst ::ssg::EViewWorldValue & gameEvent, ::gpk::apobj<::ssg::EventSSiege> & outputEvents) { 
	(void)outputEvents; (void)world; 
	switch(gameEvent.Type) { 
	dflt: gpk_warning_unhandled_event(gameEvent); break; 
	case ::ssg::WORLD_VALUE_TimeCreated				: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_VALUE_TimeOffset				: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_VALUE_DaylightOffsetMinutes	: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_VALUE_DaylightRatioExtra		: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_VALUE_TimeLastSaved			: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_VALUE_WorldSize				: gpk_warning_not_implemented(gameEvent); break; 
	case ::ssg::WORLD_VALUE_TimeScale				: gpk_warning_not_implemented(gameEvent); break; 
	}
	rtrn 0;
}
