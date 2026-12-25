#include "gpk_pool_game.h"
#include "gpk_pool_shader.h"
#include "gpk_engine_shader.h"

#include "gpk_deflate.h"
#include "gpk_ascii_color.h"
#include "gpk_gui_text.h"

#include "gpk_file.h"
#include "gpk_voxel.h"

using ::gpk::get_value_namep, ::gpk::get_enum_namep, ::gpk::failed;
GPK_USING_TYPEINT();

::gpk::error_t			d1p::poolGameSave		(const ::d1p::SPoolGame & game, ::gpk::vcsc_t fileName) {
	::gpk::au0_t					serialized;
	gpk_necs(game.Save(serialized));
	gpk_necs(::gpk::deflateFromMemory(fileName, serialized));
	return 0;
}
::gpk::error_t			d1p::poolGameLoad		(::d1p::SPoolGame & world,::gpk::vcsc_t filename) {
	::gpk::au0_t				inflated;
	gpk_necs(::gpk::inflateToMemory(filename, inflated));
	::gpk::vcu0_t				viewSerialized			= {(const ::gpk::u0_t*)inflated.begin(), inflated.size()};
	if_true_block_logf(error_printf, ::gpk::failed(world.Load(viewSerialized)), {
		if_fail_fe(::d1p::poolGameReset(world));
		return -1;
	}, "filenamee:'%s'", filename.begin());
	return 0;
}
static	::gpk::error_t	poolGameResetTest2Balls	(::d1p::SPoolGame & pool, ::d1p::SMatchState & startState) { 
	startState.CountBalls	= 2;
	::d1p::SPoolBoard			& board					= startState.Board;
	::gpk::SEngine				& engine				= pool.Engine;
	if_fail_fe(engine.SetPosition(pool.Entities.Balls[0], {0, board.BallRadius,-.5}));
	if_fail_fe(engine.SetPosition(pool.Entities.Balls[1], {0, board.BallRadius, .5}));
	for(::gpk::u2_t iBall = 0; iBall < startState.CountBalls; ++iBall) {
		const ::gpk::u2_t				iEntity					= pool.Entities.Balls[iBall];
		if_fail_fe(engine.SetDampingLinear	(iEntity, startState.Physics.Damping.ClothDisplacement	* (1.0f / 255.0f)));
		if_fail_fe(engine.SetDampingAngular	(iEntity, startState.Physics.Damping.ClothRotation		* (1.0f / 255.0f)));
		if_fail_fe(engine.SetCollides		(iEntity, true));
		if_fail_fe(engine.SetHidden			(iEntity, false));
	}
	//::gpk::n3f2_t				velocity					= {0, 0, -1.f - rand() % 30};
	//velocity.RotateY(::gpk::noiseNormal1D(pool.StartState.Seed + 2) / 20 * ((rand() % 2) ? -1 : 1));
	//engine.SetVelocity(pool.StartState.Balls[1].Entity, velocity);
	return 0;
}
static	::gpk::error_t	textureBallNumber		(::gpk::g8bgra view, ::gpk::u2_t number, const ::gpk::SRasterFont & font) { 
	sc_t						strNumber[4]			= {};
	sprintf_s(strNumber, "%i", number);
	const ::gpk::rect2i16		targetRect				= 
		{ {::gpk::s1_t(view.metrics().x / 2 - (font.CharSize.x * strlen(strNumber)) / 2), ::gpk::s1_t(view.metrics().y / 2 - font.CharSize.y / 2)}
		, font.CharSize.s1_t()
		};
	::gpk::apod<::gpk::n2u1_t>	coords;
	::gpk::textLineRaster(view.metrics(), font.CharSize, targetRect, font.Texture, strNumber, coords);
	for(::gpk::u2_t iCoord = 0; iCoord < coords.size(); ++iCoord) {
		const ::gpk::n2u1_t			coord					= coords[iCoord];
		view[coord.y][coord.x]	= ::gpk::BLACK;
	}
	return 0; 
}
static	::gpk::error_t	poolGameResetBall10		(::d1p::SPoolGame & pool, ::d1p::SMatchState & /*startState*/) { (void)pool; return 0; }
static	::gpk::error_t	poolGameResetBall9		(::d1p::SPoolGame & pool, ::d1p::SMatchState & /*startState*/) { (void)pool; return 0; }
static	::gpk::error_t	poolGameResetBall8		(::d1p::SPoolGame & pool, ::d1p::SMatchState & startState) {
	startState.CountBalls	= 16;
	::gpk::SEngine				& engine				= pool.Engine;
	const ::gpk::SRasterFont	& font					= *engine.Scene->Graphics->Fonts.Fonts[8];
	for(::gpk::u2_t iBall = 0; iBall < startState.CountBalls; ++iBall) {
		::gpk::TFuncPixelShader		& ps					= (0 == iBall) ? ::d1p::psBallCue			: (8 >= iBall) ? ::d1p::psBallSolid		: ::d1p::psBallStripped;
		const ::gpk::vcsc_t			psName					= (0 == iBall) ? ::gpk::vcst_t{"psBallCue"}	: (8 >= iBall) ? ::gpk::vcst_t{"psBallSolid"}	: ::gpk::vcs{"psBallStripped"};
		const ::gpk::u2_t				iEntity					= pool.Entities.Balls[iBall];
		if_fail_e(engine.SetOrientation		(iEntity, {0, 0, iBall ? 1.0f : 0.0f, -1}));
		if_fail_e(engine.SetDampingLinear	(iEntity, startState.Physics.Damping.ClothDisplacement	* (1.0f / 255.0f)));
		if_fail_e(engine.SetDampingAngular	(iEntity, startState.Physics.Damping.ClothRotation		* (1.0f / 255.0f)));
		if_fail_e(engine.SetCollides		(iEntity, true));
		if_fail_e(engine.SetHidden			(iEntity, false));
		if_fail_e(engine.SetShader			(iEntity, ps, psName));

		const ::gpk::SEntity		& entity				= engine.Entities[iEntity];
		const ::gpk::SRenderNode	& renderNode			= engine.Scene->RenderNodes[entity.RenderNode];
		::gpk::SSkin				& skin					= *engine.Scene->Graphics->Skins[renderNode.Skin];
		::gpk::SSurface				& surface				= *engine.Scene->Graphics->Surfaces[skin.Textures[0]];
		::gpk::SRenderMaterial		& material				= skin.Material;
		::gpk::rgbaf				color					= pool.BallColors[iBall];
		material.Color.Specular	= ::gpk::WHITE;
		material.Color.Diffuse	= color;
  		material.Color.Ambient	= material.Color.Diffuse * .1f;
		if(iBall) {
			::gpk::g8bgra				view					= {(::gpk::bgra*)surface.Data.begin(), surface.Desc.Dimensions.u2_t()};
			if_fail_e(textureBallNumber(view, iBall, font));
			//if(0 == iBall)
			//	textureBallCue(view, ::gpk::RED);
			//else if(stripped)
			//	textureBallStripped(view, font, color, iBall);
			//else
			//	textureBallSolid(view, font, color, iBall);
		}
	}
	const ::gpk::u0_t					ball1					= ::gpk::u0_t(1 + ::gpk::noise1DBase(startState.Seed + 1) % 7);
	const ::gpk::u0_t					ball5					= ::gpk::u0_t(9 + ::gpk::noise1DBase(startState.Seed + 5) % 7);
	gpk::astu0_t<d1p::MAX_BALLS>	ballOrder				= {};

	ballOrder[0]				= 0;
	ballOrder[1]				= ball1;
	ballOrder[5]				= ball5;
	ballOrder[11]				= 8;

	constexpr sc_t					ballsToSet	[12]		= {2, 3, 4, 6, 7, 8, 9, 10, 12, 13, 14, 15};
	::gpk::au0_t					ballPool				= {};
	for(::gpk::u0_t iBall = 0; ballPool.size() < ::gpk::size(ballsToSet); ++iBall) {
		if(iBall == 8)
			continue;
		if(iBall == 0)
			continue;
		if(iBall == ball1)
			continue;
		if(iBall == ball5)
			continue;
		if_fail_fe(ballPool.push_back(iBall));
	}
	for(::gpk::u2_t iBallToSet = 0; iBallToSet < ::gpk::size(ballsToSet); ++iBallToSet) { 
		::gpk::u0_t						index = ::gpk::u0_t(::gpk::noise1DBase32((::gpk::u2_t)startState.Seed + iBallToSet) % ballPool.size()); 
		ballOrder[ballsToSet[iBallToSet]]	= ballPool[index];
		gpk_necs(ballPool.remove_unordered(index)); 
	}
	::d1p::SPoolBoard			& board					= startState.Board;
	const ::gpk::f2_t					distanceFromCenter		= ::d1p::rackOriginX(board);
	gpk_necs(engine.SetPosition		(pool.BallToEntity(0), {-distanceFromCenter, board.BallRadius, 0}));
	gpk_necs(engine.SetOrientation	(pool.BallToEntity(0), {0, 0, 0, 1}));

	::gpk::u0_t						rowLen					= 5;
	::gpk::f2_t						ballDiameter			= board.BallRadius * 2;
	::gpk::n3f2_t					diagonal				= {1, 0, 1};
	diagonal				= diagonal.Normalize() * 1.25f * ballDiameter; 
	for(::gpk::u2_t iRow = 0, iBall = 1; iRow < 5; ++iRow, --rowLen) {
		::gpk::f2_t						offsetZ					= -(rowLen / 2.0f) * ballDiameter + board.BallRadius;
		for(::gpk::u2_t iColumn = 0; iColumn < rowLen; ++iColumn) {
			::gpk::n3f2_t					position				= ::gpk::n3f2_t{(distanceFromCenter + diagonal.x * 5) - iRow * diagonal.x, board.BallRadius, offsetZ + (::gpk::f2_t)iColumn * ballDiameter};
			::gpk::u2_t					iEntity					= pool.Entities.Balls[ballOrder[iBall++]];
			gpk_necs(engine.SetPosition(iEntity, position));
		}
	}
	cnstxpr ::gpk::f3_t				piPerPocket				= (::gpk::math_pi / 3);
	const ::gpk::n2f2_t			tableCenter				= {board.Table.Slate.x * .5f, board.Table.Slate.y * .5f};
	for(::gpk::u2_t iPocket = 0; iPocket < 6; ++iPocket) {
		const ::gpk::u2_t				iEntity					= pool.Entities.Pockets[iPocket];

		const ::gpk::u2_t				row						= iPocket / 3;
		const ::gpk::u2_t				column					= iPocket % 3;
		const ::gpk::n3f2_t			pocketPosition			= {tableCenter.x * column - tableCenter.x, -board.Table.PocketRadius, board.Table.Slate.y * row - tableCenter.y};
		const ::gpk::f3_t				orientationAngle		= (iPocket < 3) ? piPerPocket - piPerPocket * iPocket : (::gpk::math_pi - piPerPocket) + piPerPocket * (iPocket % 3);
		const ::gpk::quatf32		pocketOrientation		= ::gpk::quatf32{}.CreateFromAxisAngle({0, 1, 0}, orientationAngle).Normalize();
		{ // Set up rigid body
			const ::gpk::u2_t				iRigidBody					= engine.GetRigidBody(iEntity);
			engine.Integrator.Flags		[iRigidBody]				= {::gpk::BOUNDING_TYPE_Cylinder, true};
			engine.Integrator.Centers	[iRigidBody]				= {pocketPosition, pocketOrientation};
			engine.Integrator.Masses	[iRigidBody].InverseMass	= 1.0f / 9999;
		}
		::gpk::n3f2_t				pocketScale				= {};
		pocketScale.y = pocketScale.x = pocketScale.z = board.Table.PocketRadius * 2;
		gpk_necs(engine.SetMeshScale(iEntity, pocketScale, true));
		gpk_necs(engine.SetHidden	(iEntity, false));
	}
	//for(uint32_t iCushion = 0; iCushion < 6; ++iCushion) {
	//	const uint32_t								iEntity						= pool.Entities.Cushions[iCushion];
	//	::gpk::n3f2_t								cushionScale				= {};
	//	cushionScale.x = board.Table.PlayingSurface.x / 2 - board.Table.PocketRadius * 4;
	//	cushionScale.z = board.Table.PlayingSurface.y / 2 - board.Table.PocketRadius * 2;
	//	::gpk::n3f2_t								cushionPosition				= {};
	//	gpk_necs(engine.SetMeshScale(iEntity, cushionScale));
	//	if(0 == (iCushion % 3)) {
	//		//cushionPosition.x	= board.Table.PlayingSurface.x * .5 * (iCushion ? 1 : -1);
	//		//cushionScale		= {board.Table.PlayingSurface.x, 0, board.Table.PlayingSurface.y}
	//	}
	//	else {
	//		engine.SetOrientation(iEntity, {0, 1, 0, 1});
	//	}
	//}
	for(::gpk::u2_t iStick = 0; iStick < pool.Entities.Sticks.size(); ++iStick) {
		const ::gpk::u2_t			iEntity			= pool.Entities.Sticks[iStick];
		::gpk::quatf32			orientation		= {0, 0, 1, 1};
		orientation.Normalize();
		pool.Engine.SetOrientation(iEntity, orientation);
	}
	return 0;
}

::gpk::error_t		d1p::poolGameReset		(::d1p::SPoolGame & pool) {
	pool.MatchState.Reset();
	return ::d1p::poolGameReset(pool, pool.MatchState);
}

::gpk::error_t		d1p::poolGameReset		(::d1p::SPoolGame & pool, ::d1p::SMatchState & startState) {
	pool.Engine.Integrator.Reset();

	::gpk::clear(pool.LastFrameContactsBall, pool.LastFrameContactsCushion, pool.TurnHistory, pool.BallEventHistory);
	
	::gpk::SEngine			& engine				= pool.Engine;
	for(::gpk::u2_t iBody = 0; iBody < engine.Integrator.Flags.size(); ++iBody)
		engine.Integrator.Flags[iBody].UpdatedTransform		= false;

	::d1p::SPoolBoard		& board					= startState.Board;
	for(::gpk::u2_t iBall = 0; iBall < ::d1p::MAX_BALLS; ++iBall) {
		pool.PositionDeltas[iBall].clear();
		const ::gpk::u2_t			iEntity					= pool.Entities.Balls[iBall];
		gpk_necs(engine.SetMeshScale	(iEntity, {board.BallRadius * 2, board.BallRadius * 2, board.BallRadius * 2}, true));
		//gpk_necs(engine.SetPosition		(iEntity, {}));
		//gpk_necs(engine.SetOrientation	(iEntity, {0, 0, iBall ? 1.0f : 0.0f, -1}));
		gpk_necs(engine.SetMass			(iEntity, startState.Physics.BallGrams / 1000.0f));
		gpk_necs(engine.SetHidden		(iEntity, true));
		gpk_necs(engine.SetCollides		(iEntity, false));
	}

	gpk_necs(engine.SetMeshScale(pool.Entities.Table, {board.Table.Slate.x, 1, board.Table.Slate.y}, true));
	gpk_necs(engine.SetPosition (pool.Entities.Table, {}));
	gpk_necs(engine.InvalidateTransform(pool.Entities.Table));
	//constexpr double		piPerPocket					= (::gpk::math_pi / 3);
	for(::gpk::u2_t iPocket = 0; iPocket < pool.Entities.Pockets.size(); ++iPocket) {
		const ::gpk::u2_t			iEntity						= pool.Entities.Pockets[iPocket];
		gpk_necs(engine.SetMeshScale(iEntity, {board.Table.PocketRadius * 2, board.Table.PocketRadius * 2, board.Table.PocketRadius * 2}, true));
		gpk_necs(engine.SetHidden	(iEntity, true));
	}

	for(::gpk::u2_t iCushion = 0; iCushion < pool.Entities.Cushions.size(); ++iCushion) {
		const ::gpk::u1_t			cushionEntity			= pool.Entities.Cushions[iCushion];
		gpk_necs(engine.SetHidden(cushionEntity, true));
		for(::gpk::u2_t iFace = 0; iFace < 6; ++iFace) {
			if(engine.Entities.Children[cushionEntity] && engine.Entities.Children[cushionEntity]->size() > iFace)
				gpk_necs(engine.SetHidden((*engine.Entities.Children[cushionEntity])[iFace], true));
		}
	}

	::gpk::m4f32			mRotation;
	mRotation.SetOrientation(::gpk::quatf32{0, 0, 1, 1}.Normalize());
	for(::gpk::u0_t iStick = 0; iStick < pool.Entities.Sticks.size(); ++iStick) {
		const ::gpk::u1_t			stickEntity			= pool.Entities.Sticks[iStick];
		gpk_necs(engine.SetMeshScale	(stickEntity, {.01f, board.Table.Slate.y, .01f}, true));
		engine.Scene->RenderNodes.BaseTransforms[engine.Entities[stickEntity].RenderNode].Model *= mRotation;
		gpk_necs(engine.SetMeshPosition	(stickEntity, {-board.BallRadius * 2, 0, 0}));
		gpk_necs(engine.SetHidden		(stickEntity, iStick));
	}

	pool.Teams[0] = pool.Teams[1] = {2};

	for(::gpk::u0_t iPlayer = 0; iPlayer < pool.Players.size(); ++iPlayer) {
		pool.Players[iPlayer].StickControl				= {};
		pool.Teams[iPlayer % 2].Players[iPlayer / 2]	= iPlayer;
	}

	switch(startState.Mode) {
	default:
	case ::d1p::POOL_GAME_MODE_9Ball		: gpk_necs(::poolGameResetBall9		(pool, startState)); break;
	case ::d1p::POOL_GAME_MODE_8Ball		: gpk_necs(::poolGameResetBall8		(pool, startState)); break;
	case ::d1p::POOL_GAME_MODE_10Ball		: gpk_necs(::poolGameResetBall10	(pool, startState)); break;
	case ::d1p::POOL_GAME_MODE_Test2Balls	: gpk_necs(::poolGameResetTest2Balls(pool, startState)); break;
	}
	pool.MatchState		= startState;
	gpk_necs(pool.Engine.Update(0));

	return 0;
}

::gpk::error_t			d1p::poolGameSetup			(::d1p::SPoolGame & pool) {
	::d1p::SPoolEngine			& engine					= pool.Engine;
	gpk_necs(::gpk::rasterFontDefaults(engine.Scene->Graphics->Fonts));

	{	// table 
		::gpk::SParamsGrid			argsGrid					= {};
		//argsGrid.CellCount		= {4, 4};
		gpk_necs(pool.Entities.Table = (::gpk::u1_t)engine.CreateGrid(argsGrid));
		gpk_necs(engine.SetShader(pool.Entities.Table, ::d1p::psTableCloth, "psTableCloth"));
		gpk_necs(engine.SetColorDiffuse(pool.Entities.Table, ::gpk::DARKRED));
		//for(uint32_t iFace = 0; iFace < 6; ++iFace)
		//	gpk_necs(engine.SetShader((*engine.Entities.Children[pool.Entities.Table])[iFace], ::d1p::psTableCloth, "psHidden"));
	}

	{	// balls
		::gpk::SParamsSphere		params			= {};
		params.CellCount	= {24, 24};
		params.Radius		= .5f;
		params.Origin		= {};
		params.Reverse		= false;
		params.Circumference	= 1.f;
		gpk_necs(pool.Entities.Balls[0]	= (::gpk::u1_t)engine.CreateSphere(params));
		gpk_necs(engine.SetShader(pool.Entities.Balls[0], ::d1p::psBallSolid, "psBallSolid"));
		for(::gpk::u2_t iBall = 1; iBall < ::d1p::MAX_BALLS; ++iBall) 
			gpk_necs(pool.Entities.Balls[iBall] = (::gpk::u1_t)engine.Clone(pool.Entities.Balls[0], true, true, true));
	}

	//gpk_necs(engine.SetShader((*engine.Entities.Children[pool.Entities.Table])[::gpk::VOXEL_FACE_Top], ::d1p::psTableCloth, "psTableCloth"));
	//gpk_necs(engine.SetColorDiffuse((*engine.Entities.Children[pool.Entities.Table])[::gpk::VOXEL_FACE_Top], ::gpk::RED * .5f));
	{	// pockets
		::gpk::SParamsCylinderWall		params;
		params.Circumference	= .65f;
		params.CellCount		= {16, 16};
		params.Reverse			= true;
		params.Height			= 1;
		params.Radius			= {.1f, .5f};

		::gpk::u1_t					iPocketEntity			= (::gpk::u1_t)engine.CreateCylinderWall(params);
		gpk_necs(pool.Entities.Pockets[0] = iPocketEntity);
		gpk_necs(engine.SetColorDiffuse(iPocketEntity, ::gpk::DARKGRAY * .5f));
		gpk_necs(engine.SetShader(iPocketEntity, ::d1p::psPocket, "psPocket"));
		for(::gpk::u2_t iPocket = 1; iPocket < ::d1p::MAX_POCKETS; ++iPocket) 
			gpk_necs(pool.Entities.Pockets[iPocket] = (::gpk::u1_t)engine.Clone(pool.Entities.Pockets[0], false, false, false));
	}

	{	// sticks
		::gpk::SParamsCylinderWall	params				= {};
		params.CellCount		= {8, 1};
		gpk_necs(pool.Entities.Sticks[0] = (::gpk::u1_t)engine.CreateCylinderWall(params));
		gpk_necs(engine.SetShader(pool.Entities.Sticks[0], ::d1p::psStick, "psStick"));
		for(::gpk::u2_t iPlayer = 1; iPlayer < pool.Entities.Sticks.size(); ++iPlayer)
			gpk_necs(pool.Entities.Sticks[iPlayer]	= (::gpk::u1_t)engine.Clone(pool.Entities.Sticks[0], true, true, false));
	}

	//gpk_necs(pool.Entities.Cushions[0] = (uint16_t)engine.CreateTableCushion());
	//for(uint32_t iFace = 1; iFace < 6; ++iFace)
	//	gpk_necs(engine.SetShader((*engine.Entities.Children[pool.Entities.Cushions[0]])[iFace], ::d1p::psTableCloth, "psTableCloth"));
	//
	//for(uint32_t iCushion = 1; iCushion < pool.Entities.Cushions.size(); ++iCushion) 
	//	gpk_necs(pool.Entities.Cushions[iCushion] = (uint16_t)engine.Clone(pool.Entities.Cushions[0], false, false, false));	

	gpk_necs(::d1p::poolGameReset(pool));
	return 0;
}

static	::gpk::error_t	geometryBuildTableCushion	(::gpk::SGeometryBuffers & output) {
	stacxpr	::gpk::n3f2_t		TABLE_CUSHION_POSITIONS	[8]		= 
		{ {0, 1, 0}, {1, 1, 0}, {0, 1, 1}, {1, 1, 1}	// top face
		, {0, 0, 0}, {1, 0, 0}, {0, 1, 1}, {1, 1, 1}	// diagonal face
		};

	stacxpr	::gpk::n2f2_t		TABLE_CUSHION_UV		[8]		= 
		{ {0, 0}, {1, 0}, {0, 1}, {1, 1}
		, {0, 0}, {1, 0}, {0, 1}, {1, 1}
		};

	stacxpr	::gpk::n3f2_t		TABLE_CUSHION_NORMALS	[8]		= 
		{ {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0}
		, {0, -1, -1}, {0, -1, -1}, {0, -1, -1}, {0, -1, -1}
		};

	stacxpr	::gpk::u2_t			TABLE_CUSHION_INDICES	[12]	= 
		{ 0 + 0, 0 + 1, 0 + 2, 0 + 1, 0 + 3, 0 + 2
		, 4 + 0, 4 + 2, 4 + 1, 4 + 1, 4 + 2, 4 + 3
		};

	output.PositionIndices	= TABLE_CUSHION_INDICES;
	output.Positions		= TABLE_CUSHION_POSITIONS;
	output.Normals			= TABLE_CUSHION_NORMALS;
	output.TextureCoords	= TABLE_CUSHION_UV;

	for(::gpk::u2_t iNormal = 0; iNormal < output.Normals.size(); ++iNormal) 
		output.Normals[iNormal]	= output.Normals[iNormal].Normalize();

	return 0;
}

::gpk::error_t		d1p::SPoolEngine::CreateTableCushion	()	{
	::gpk::SGeometryBuffers	geometry;
	::geometryBuildTableCushion(geometry);

	::gpk::s2_t					iEntity								= this->Entities.Create();
	Entities.Names[iEntity]	= ::gpk::vcs{"TableCushion"};
	::gpk::SEntity	& entity							= Entities[iEntity];
	entity.RenderNode	= Scene->RenderNodes.Create();;
	Integrator.BoundingVolumes[entity.RigidBody = this->Integrator.Create()].HalfSizes = {0.5f, 0.5f, 0.5f};

	::gpk::pobj<::gpk::SRenderBuffer>	pIndicesVertex;
	::gpk::pobj<::gpk::SRenderBuffer>	pVertices;
	::gpk::pobj<::gpk::SRenderBuffer>	pNormals;
	::gpk::pobj<::gpk::SRenderBuffer>	pUV;

	pIndicesVertex	->Desc.Format	= ::gpk::DATA_TYPE_UINT16;
	pIndicesVertex	->Desc.Usage	= ::gpk::BUFFER_USAGE_Index;

	pVertices		->Desc.Format	= ::gpk::DATA_TYPE_FLOAT32_3;
	pVertices		->Desc.Usage	= ::gpk::BUFFER_USAGE_Position;

	pNormals		->Desc.Format	= ::gpk::DATA_TYPE_FLOAT32_3;
	pNormals		->Desc.Usage	= ::gpk::BUFFER_USAGE_Normal;

	pUV				->Desc.Format	= ::gpk::DATA_TYPE_FLOAT32_2;
	pUV				->Desc.Usage	= ::gpk::BUFFER_USAGE_UV;

	pIndicesVertex	->Data.resize(geometry.PositionIndices	.byte_count() / 2);
	::gpk::vu1_t				viewIndices							= {(::gpk::u1_t*)pIndicesVertex->Data.begin(), geometry.PositionIndices.size()};
	for(::gpk::u2_t index = 0; index < geometry.PositionIndices.size(); ++index) {
		viewIndices[index] = (::gpk::u1_t)geometry.PositionIndices[index];
	}
	//memcpy(&pIndicesVertex	->Data[0], geometry.PositionIndices	.begin(), pIndicesVertex	->Data.size());

	pVertices	->Data.resize(geometry.Positions		.byte_count());
	pNormals	->Data.resize(geometry.Normals			.byte_count());
	pUV			->Data.resize(geometry.TextureCoords	.byte_count());
	memcpy(&pVertices	->Data[0], geometry.Positions		.begin(), pVertices	->Data.size());
	memcpy(&pNormals	->Data[0], geometry.Normals			.begin(), pNormals	->Data.size());
	memcpy(&pUV			->Data[0], geometry.TextureCoords	.begin(), pUV		->Data.size());

	::gpk::u2_t								iVertices				= (::gpk::u2_t)Scene->Graphics->Buffers.push_back(pVertices);
	::gpk::u2_t								iNormals				= (::gpk::u2_t)Scene->Graphics->Buffers.push_back(pNormals);
	::gpk::u2_t								iUV						= (::gpk::u2_t)Scene->Graphics->Buffers.push_back(pUV);
	::gpk::u2_t								iIndicesVertex			= (::gpk::u2_t)Scene->Graphics->Buffers.push_back(pIndicesVertex);

	::gpk::u2_t								iMesh					= (::gpk::u2_t)Scene->Graphics->Meshes.Create();
	::gpk::pobj<::gpk::SGeometryMesh>		& mesh					= Scene->Graphics->Meshes[iMesh];
	Scene->Graphics->Meshes.Names[iMesh]	= ::gpk::vcs{"Cushion"};
	mesh->GeometryBuffers.append({iIndicesVertex, iVertices, iNormals, iUV});

	mesh->Desc.Mode						= ::gpk::MESH_MODE_List;
	mesh->Desc.Type						= ::gpk::GEOMETRY_TYPE_Triangle;
	mesh->Desc.NormalMode				= ::gpk::NORMAL_MODE_Point;

	::gpk::u2_t								iSkin					= (::gpk::u2_t)Scene->Graphics->Skins.Create();
	::gpk::pobj<::gpk::SSkin>				& skin					= Scene->Graphics->Skins.Elements[iSkin];
	skin->Material.Color.Ambient		= ::gpk::bgra(::gpk::ASCII_PALETTE[3]) * .1f;
	skin->Material.Color.Diffuse		= ::gpk::bgra(::gpk::ASCII_PALETTE[3]);
	skin->Material.Color.Specular		= ::gpk::WHITE;
	skin->Material.SpecularPower		= 0.5f;

	::gpk::u2_t								iSurface				= (::gpk::u2_t)Scene->Graphics->Surfaces.Create();
	skin->Textures.push_back(iSurface);

	skin->Material.Color.Ambient		*= .1f;

	::gpk::pobj<::gpk::SSurface>			& surface				= Scene->Graphics->Surfaces[iSurface];
	surface->Desc.ColorType				= ::gpk::COLOR_TYPE_BGRA;
	surface->Desc.MethodCompression		= 0;
	surface->Desc.MethodFilter			= 0;
	surface->Desc.MethodInterlace		= 0;
	surface->Desc.Dimensions			= {32, 32};
	surface->Data.resize(surface->Desc.Dimensions.Area() * sizeof(::gpk::bgra));
	memset(surface->Data.begin(), 0xFF, surface->Data.size());
	::gpk::g8bgra				view					= {(::gpk::bgra*)surface->Data.begin(), surface->Desc.Dimensions.u2_t()};
	::gpk::rgba								color					= {::gpk::ASCII_PALETTE[rand() % 16]};
	for(::gpk::u2_t y = surface->Desc.Dimensions.y / 3; y < surface->Desc.Dimensions.y / 3U * 2U; ++y)
	for(::gpk::u2_t x = 0; x < surface->Desc.Dimensions.x; ++x)
		view[y][x]	= color;

	mesh->GeometrySlices.resize(1);	// one per face
	::gpk::SGeometrySlice					& slice					= mesh->GeometrySlices[0];
	slice.Slice							= {0, geometry.PositionIndices.size()};

	::gpk::SRenderNode						& renderNode						= Scene->RenderNodes.RenderNodes[entity.RenderNode];
	renderNode.Skin						= iSkin;
	renderNode.Mesh						= iMesh;
	renderNode.Slice					= 0;
	Scene->Graphics->Shaders[renderNode.Shader = Scene->Graphics->Shaders.push_back({})].create(::gpk::psSolid);
	return iEntity;
}

//static	::gpk::error_t	textureBallStripped		(::gpk::g8bgra view, const ::gpk::SRasterFont & font, ::gpk::bgra color, uint32_t number) { 
//	memset(view.begin(), 0xFF, view.byte_count());
//
//	::gpk::n2<uint32_t>					viewCenter				= view.metrics() / 2;
//	::gpk::SSlice<uint16_t>						colorBand				= {uint16_t(view.metrics().y / 3), uint16_t(view.metrics().y / 3 * 2)};
//	for(uint32_t y = colorBand.Begin; y < colorBand.End; ++y)
//	for(uint32_t x = 0; x < view.metrics().x; ++x) {
//		if((viewCenter - ::gpk::n2<uint32_t>{x, y}).Length() < view.metrics().y / 7)
//			view[y][x]								= ::gpk::WHITE;
//		else
//			view[y][x]								= color;
//	}
//
//	::textureBallNumber(view, number, font);
//	return 0; 
//}
//
//static	::gpk::error_t	textureBallSolid		(::gpk::g8bgra view, const ::gpk::SRasterFont & font, ::gpk::bgra color, uint32_t number) { 
//	::gpk::n2<uint32_t>					viewCenter				= view.metrics() / 2;
//
//	for(uint32_t y = 0; y < view.metrics().y; ++y)
//	for(uint32_t x = 0; x < view.metrics().x; ++x) {
//		if((viewCenter - ::gpk::n2<uint32_t>{x, y}).Length() < view.metrics().y / 7)
//			view[y][x]								= ::gpk::WHITE;
//		else
//			view[y][x]								= color;
//	}
//
//	::textureBallNumber(view, number, font);
//	return 0; 
//}
//
//static	::gpk::error_t	textureBallCue			(::gpk::g8bgra view, ::gpk::bgra color) {
//	::gpk::n2f						viewCenter				= view.metrics().f2_t() / 2;
//	::gpk::n2f						pointCenters[]			= 
//		{ {0, viewCenter.y}
//		, {view.metrics().x / 4.0f * 1, viewCenter.y}
//		, {view.metrics().x / 4.0f * 2, viewCenter.y}
//		, {view.metrics().x / 4.0f * 3, viewCenter.y}
//		, {view.metrics().x * 1.0f, viewCenter.y}
//		};
//	float										pointRadius				= view.metrics().y / 16.0f;
//	if(0 == pointRadius)
//		pointRadius = 3;
//
//	memset(view.begin(), 0xFF, view.byte_count());
//	for(uint32_t y = 0; y < view.metrics().y; ++y)
//	for(uint32_t x = 0; x < view.metrics().x; ++x) {
//		if(y <= pointRadius)
//			view[y][x]								= color;
//		else if(y >= (view.metrics().y - pointRadius - 1.0f))
//			view[y][x]								= color;
//		else {
//			for(uint32_t iPoint = 0; iPoint < ::gpk::size(pointCenters); ++iPoint) {
//				::gpk::n2f					pointCenter			= pointCenters[iPoint];
//				if((pointCenter - ::gpk::n2f{x + .0f, y + .0f}).Length() <= pointRadius + 1.0f)
//					view[y][x]								= color;
//			}
//		}
//	}
//
//	return 0; 
//}
