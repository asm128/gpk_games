#include "gpk_event.h"

#ifndef SSG_EVENT_GAME_H
#define SSG_EVENT_GAME_H

nmsp ssg
{
#pragma pack(push, 1)
	GDEFINE_ENUM_TYPE (ADMIN_GAME, ::gpk::u0_t);
	GDEFINE_ENUM_VALUE(ADMIN_GAME, Initialize	, 0);
	GDEFINE_ENUM_VALUE(ADMIN_GAME, Hide			, 1);
	GDEFINE_ENUM_VALUE(ADMIN_GAME, Initialize	, 2); 
	GDEFINE_ENUM_VALUE(ADMIN_GAME, Reset		, 3); 
	tydf	::gpk::SEvent		<ADMIN_GAME>	EventAdminGame;
	tydf	::gpk::SEventView	<ADMIN_GAME>	EViewAdminGame;
#pragma pack(pop)
} // namespace

#endif // SSG_EVENT_GAME_H