#include "gpk_pool_game.h"
#include "gpk_engine_shader.h"

#include "gpk_timer.h"

::gpk::error_t			d1p::poolGameDraw				
	( ::d1p::SPoolGame		& pool
	, ::gpk::rtbgra8d32		& backBuffer
	, const ::gpk::n3f2_t	& cameraPosition
	, const ::gpk::n3f2_t	& cameraTarget
	, const ::gpk::n3f2_t	& cameraUp
	, ::gpk::f3_t				totalSeconds
	) {

	const ::gpk::n2u1_t			offscreenMetrics	= backBuffer.Color.View.metrics16();

	::gpk::SEngineSceneConstants	constants		= {};
	constants.CameraPosition	= cameraPosition;
	constants.CameraFront		= (cameraTarget - cameraPosition).Normalized();
	constants.LightPosition		= {0, 10, 0};
	constants.LightDirection	= {0, -1, 0};

	::gpk::minmax				nearFar 			= {.0001f, 10.0f}; 

	constants.View.LookAt(cameraPosition, cameraTarget, cameraUp);
	constants.Perspective.FieldOfView(.25 * ::gpk::math_pi, offscreenMetrics.x / (::gpk::f3_t)offscreenMetrics.y, nearFar.Min, nearFar.Max);
	constants.Screen.ViewportLH(offscreenMetrics);
	constants.VP			= constants.View * constants.Perspective;
	constants.VPS			= constants.VP * constants.Screen;

	::gpk::STimer				timer;
	::gpk::SEngine				& engine			= pool.Engine;

	::gpk::an3f32				& wireframePixelCoords	= engine.Scene->RenderCache.VertexShaderCache.WireframePixelCoords;
	for(::gpk::u2_t iBall = 0; iBall < pool.MatchState.CountBalls; ++iBall) {
		for(::gpk::u2_t iDelta = ::gpk::max(0, (::gpk::s2_t)pool.PositionDeltas[iBall].size() - 20); iDelta < pool.PositionDeltas[iBall].size(); ++iDelta) {
			::gpk::line3<::gpk::f2_t>			screenDelta			= pool.PositionDeltas[iBall][iDelta];
			wireframePixelCoords.clear();
			screenDelta.A.y = screenDelta.B.y = 0;
			::gpk::drawLine(offscreenMetrics, screenDelta, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
			for(::gpk::u2_t iCoord = 0; iCoord < wireframePixelCoords.size(); ++iCoord) {
				::gpk::n3<::gpk::s1_t>								coord					= wireframePixelCoords[iCoord].s1_t();
				backBuffer.Color.View[coord.y][coord.x]		= pool.BallColors[iBall];
			}
		}
	}

	const ::gpk::n2f2_t			halfDimensions		= pool.MatchState.Board.Table.Slate * .5;

	wireframePixelCoords.clear();
	const ::gpk::n3f2_t			limitsBottom	[4]	=
		{ { halfDimensions.x, .0f,  halfDimensions.y}
		, {-halfDimensions.x, .0f,  halfDimensions.y}
		, { halfDimensions.x, .0f, -halfDimensions.y}
		, {-halfDimensions.x, .0f, -halfDimensions.y}
		};

	const	::gpk::n3f2_t		limitsTop		[4]	= 
		{ limitsBottom[0] + ::gpk::n3f2_t{0, pool.MatchState.Board.Table.Height, 0}
		, limitsBottom[1] + ::gpk::n3f2_t{0, pool.MatchState.Board.Table.Height, 0}
		, limitsBottom[2] + ::gpk::n3f2_t{0, pool.MatchState.Board.Table.Height, 0}
		, limitsBottom[3] + ::gpk::n3f2_t{0, pool.MatchState.Board.Table.Height, 0}
		};

	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsBottom[3], limitsBottom[2]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsBottom[3], limitsBottom[1]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsBottom[0], limitsBottom[1]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsBottom[0], limitsBottom[2]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsTop[3], limitsTop[2]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsTop[3], limitsTop[1]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsTop[0], limitsTop[1]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsTop[0], limitsTop[2]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsBottom[0], limitsTop[0]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsBottom[1], limitsTop[1]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsBottom[2], limitsTop[2]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);
	::gpk::drawLine(offscreenMetrics, ::gpk::line3<::gpk::f2_t>{limitsBottom[3], limitsTop[3]}, constants.VPS, wireframePixelCoords, backBuffer.DepthStencil);

	for(::gpk::u2_t iCoord = 0; iCoord < wireframePixelCoords.size(); ++iCoord) {
		::gpk::n3s1_t				coord		= wireframePixelCoords[iCoord].s1_t();
		::gpk::rgbaf				color		= 
			{ (::gpk::f2_t)(totalSeconds - iCoord / 1.0f / totalSeconds)
			, (::gpk::f2_t)(totalSeconds - iCoord / 2.0f / totalSeconds)
			, (::gpk::f2_t)(totalSeconds - iCoord / 3.0f / totalSeconds)
			};
		backBuffer.Color.View[coord.y][coord.x]	= color;
	}

	gpk_necs(::gpk::drawScene(backBuffer.Color.View, backBuffer.DepthStencil.View, engine.Scene->RenderCache, *engine.Scene, cameraPosition, cameraTarget, cameraUp, nearFar));
	timer.Frame();
	info_printf("Render scene in %f seconds", timer.LastTimeSeconds);
	return 0;
}
