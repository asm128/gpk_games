#include "gpk_event.h"

#ifndef SSG_EVENT_VEHICLE_H_23701
#define SSG_EVENT_VEHICLE_H_23701

nmsp ssg
{
#pragma pack(push, 1)
	GDEFINE_ENUM_TYPE (ACT_ENGINES, ::gpk::u0_t);
	GDEFINE_ENUM_VALUE(ACT_ENGINES, Off			, 0); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_ENGINES, On			, 1); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_ENGINES, Accelerate	, 2); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_ENGINES, Decelerate	, 3); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_ENGINES, Nitro		, 4); // Used with an SArgsEvent structure.
	tydf	::gpk::SEvent		<ACT_ENGINES>	EventEngine;
	tydf	::gpk::SEventView	<ACT_ENGINES>	EViewEngine;

	GDEFINE_ENUM_TYPE (ACT_WHEELED, ::gpk::u0_t);
	GDEFINE_ENUM_VALUE(ACT_WHEELED, Turn		, 0); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_WHEELED, Brake		, 1); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_WHEELED, Reverse		, 2); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_WHEELED, Handbrake	, 3); // Used with an SArgsEvent structure.
	tydf	::gpk::SEvent		<ACT_WHEELED>	EventWheeled;
	tydf	::gpk::SEventView	<ACT_WHEELED>	EViewWheeled;

	GDEFINE_ENUM_TYPE (ACT_SAILING, ::gpk::u0_t);
	GDEFINE_ENUM_VALUE(ACT_SAILING, Turn		, 0); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_SAILING, Brake		, 1); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_SAILING, Reverse		, 2); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_SAILING, Handbrake	, 3); // Used with an SArgsEvent structure.
	tydf	::gpk::SEvent		<ACT_SAILING>	EventSail;
	tydf	::gpk::SEventView	<ACT_SAILING>	EViewSail;

	GDEFINE_ENUM_TYPE (ACT_AIRSHIP, ::gpk::u0_t);
	GDEFINE_ENUM_VALUE(ACT_AIRSHIP, Turn		, 0); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_AIRSHIP, Brake		, 1); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_AIRSHIP, Reverse		, 2); // Used with an SArgsEvent structure.
	GDEFINE_ENUM_VALUE(ACT_AIRSHIP, Handbrake	, 3); // Used with an SArgsEvent structure.
	tydf	::gpk::SEvent		<ACT_AIRSHIP>	EventAircraft;
	tydf	::gpk::SEventView	<ACT_AIRSHIP>	EViewAircraft;
#pragma pack(pop)
} // namespace

#endif // SSG_EVENT_VEHICLE_H_23701