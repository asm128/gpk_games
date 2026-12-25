#include "gpk_engine_scene.h"

#ifndef GPK_POOL_SHADER_H_098273498237423
#define GPK_POOL_SHADER_H_098273498237423

nmsp d1p
{
	::gpk::err_t	psTableCloth	(cnst ::gpk::SEngineSceneConstants & constants, cnst ::gpk::SPSIn & inPS, ::gpk::bgra & outputPixel);
	::gpk::err_t	psTableCushion	(cnst ::gpk::SEngineSceneConstants & constants, cnst ::gpk::SPSIn & inPS, ::gpk::bgra & outputPixel);
	::gpk::err_t	psPocket		(cnst ::gpk::SEngineSceneConstants & constants, cnst ::gpk::SPSIn & inPS, ::gpk::bgra & outputPixel);
	::gpk::err_t	psStick			(cnst ::gpk::SEngineSceneConstants & constants, cnst ::gpk::SPSIn & inPS, ::gpk::bgra & outputPixel);
	::gpk::err_t	psBallCue		(cnst ::gpk::SEngineSceneConstants & constants, cnst ::gpk::SPSIn & inPS, ::gpk::bgra & outputPixel);
	::gpk::err_t	psBallSolid		(cnst ::gpk::SEngineSceneConstants & constants, cnst ::gpk::SPSIn & inPS, ::gpk::bgra & outputPixel);
	::gpk::err_t	psBallStripped	(cnst ::gpk::SEngineSceneConstants & constants, cnst ::gpk::SPSIn & inPS, ::gpk::bgra & outputPixel);
} // namespace 

#endif // GPK_POOL_SHADER_H_098273498237423