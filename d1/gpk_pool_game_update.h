#include "gpk_pool_game.h"

#ifndef GPK_POOL_GAME_UPDATE_H_2348723524
#define GPK_POOL_GAME_UPDATE_H_2348723524

nmsp d1p 
{
	::gpk::err_t	processInputEvents		(::d1p::SPoolGame & pool, ::gpk::view<cnst ::d1p::SEventPlayer> inputEvents, ::gpk::apobj<::d1p::SEventPool> & outputEvents);
	::gpk::err_t	poolGamePhysicsUpdate	(::d1p::SPoolGame & pool, ::gpk::apobj<::d1p::SEventPool> & outputEvents, ::gpk::f3_t secondsElapsed);
	::gpk::err_t	evaluateTurnProgress	(::d1p::SPoolGame & pool, ::gpk::apobj<::d1p::SEventPool> & outputEvents, ::gpk::u2_t eventOffset);

	::gpk::err_t	debugPrintMatchState	(cnst ::d1p::SMatchState & matchState);
	::gpk::err_t	debugPrintStickControl	(cnst ::d1p::SStickControl & stickControl);
	::gpk::err_t	debugPrintTurnInfo		(cnst ::d1p::STurnInfo & turnInfo);
} // namespace

#endif // GPK_POOL_GAME_UPDATE_H_2348723524