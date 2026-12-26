#include "ssiege_game_handle.h"
#include "ssiege_game.h"
#include "gpk_timer.h"

usng ::gpk::get_value_namep, ::gpk::get_enum_namep, ::gpk::failed;
GPK_USING_TYPEINT();

stxp	::gpk::u2_t			DEFAULT_ARM_COUNT		= 6;

stxp	::gpk::f2_t				SCALE_SHIP				= .001f;	// 

stxp	::gpk::f2_t				SHIP_CORE_RADIUS		= SCALE_SHIP * .5f;	// the ship core diameter represents the size unit
// 
stxp	::gpk::f2_t				SHIP_RING_HEIGHT		= SHIP_CORE_RADIUS * 2;							// 
stxp	::gpk::f2_t				SHIP_RING_RADIUS_MAX	= SHIP_CORE_RADIUS * 10;						// 
stxp	::gpk::minmaxf2_t	SHIP_RING_RADIUS		= {SHIP_RING_RADIUS_MAX - SHIP_CORE_RADIUS, SHIP_RING_RADIUS_MAX};	// 
stxp	::gpk::f2_t				SHIP_RING_BORDER		= SHIP_RING_RADIUS.Length();	// 
stxp	::gpk::f2_t				SHIP_RING_THICKNESS		= ::gpk::max(SHIP_RING_HEIGHT, SHIP_RING_BORDER);	// 

stxp	::gpk::f2_t				SHIP_CRANE_BOX			= SHIP_RING_THICKNESS + SHIP_RING_THICKNESS * .5f;	// 
stxp	::gpk::f2_t				SHIP_CRANE_BOX_HALF		= SHIP_CRANE_BOX * .5f;	// 
stxp	::gpk::f2_t				SHIP_CRANE_IRON			= SHIP_CRANE_BOX_HALF * .125f;		// 
stxp	::gpk::f2_t				SHIP_CRANE_IRON_HALF	= SHIP_CRANE_IRON * .5f;		// 
stxp	::gpk::f2_t				SHIP_CRANE_WHEEL_RADIUS	= SHIP_CRANE_BOX_HALF * .5f;		// 
stxp	::gpk::f2_t				SHIP_CRANE_WHEEL_HEIGHT	= SHIP_CRANE_BOX_HALF * .5f;		// 

stxp	::gpk::f2_t				SHIP_ARM_RADIUS			= SHIP_CORE_RADIUS * .125f;	// 
stxp	::gpk::f2_t				SHIP_ARM_LENGTH			= SHIP_RING_RADIUS_MAX;	// 

stxp	::gpk::f2_t				SHIP_GRIP_HEIGHT		= SHIP_CORE_RADIUS * 5;							// 
stxp	::gpk::f2_t				SHIP_GRIP_RADIUS_MAX	= SHIP_CORE_RADIUS * 3;						// 
stxp	::gpk::minmaxf2_t	SHIP_GRIP_RADIUS		= {SHIP_GRIP_RADIUS_MAX - SHIP_CORE_RADIUS * .125f, SHIP_GRIP_RADIUS_MAX};	// 

sttc	::gpk::err_t	createShipCore		(::gpk::SEngine & engine) {
	::gpk::SParamsSphere		sphere				= {};
	sphere.Radius			= ::SHIP_CORE_RADIUS;
	::gpk::eid_t				iShip; 
	gpk_necs(iShip = engine.CreateSphere(sphere, "Ship Core"));
	engine.SetRotation(iShip, ::gpk::n3f2_t{0, 0, ::gpk::f2_t(::gpk::math_pi_2 * .15)});
	rtrn iShip;
}

sttc	::gpk::err_t	createShipRing		(::gpk::SEngine & engine, ::gpk::vcs entityName = "Ship Ring") {
	::gpk::eid_t				iShipRing; 
	{
		::gpk::SParamsTube			ring				= {};
		ring.Origin.y			= ::SHIP_RING_HEIGHT * .5f;
		ring.Height				= ::SHIP_RING_HEIGHT;
		ring.RadiusYMin			= ::SHIP_RING_RADIUS;
		ring.RadiusYMax			= ::SHIP_RING_RADIUS;
		ring.CellCount.x		= 32;

		gpk_necs(iShipRing = engine.CreateTube(ring, entityName));
	}
	{
		::gpk::SParamsCircle		energy				= {};
		energy.Radius			= ::SHIP_RING_RADIUS.Min;
		energy.Slices			= 32;

		::gpk::eid_t				iRingEnergy; 
		gpk_necs(iRingEnergy = engine.CreateDisc(energy, "Energy Disc"));
		engine.SetColorDiffuse(iRingEnergy, {.2f, .5f, 1, .25f});
		engine.Entities.SetParent(iRingEnergy, iShipRing);
	}
	engine.SetRotation(iShipRing, ::gpk::n3f2_t{0, ::gpk::f2_t(::gpk::math_pi * .25),});
	rtrn iShipRing; 
}

sttc	::gpk::err_t	createShipCraneBox		(::gpk::SEngine & engine) {
	::gpk::eid_t				iArmRoot;
	{	// construct the grip around the ship ring
		::gpk::SParamsBox			base					= {};
		base.HalfSizes.From(::SHIP_CRANE_BOX * .5f);
		base.Origin				= base.HalfSizes;
		gpk_necs(iArmRoot = engine.CreateBox(base, "Crane Base"));
		engine.SetColorDiffuse(iArmRoot, {1, 1, 1, .25f});
		//engine.SetHidden(iArmRoot, true);
	}
	for(::gpk::u2_t iAxis = 0; iAxis < 3; ++iAxis)
	for(::gpk::u2_t iIron = 0; iIron < 4; ++iIron) {
		::gpk::eid_t				iArmBaseBorder;
		::gpk::SParamsBox			iron					= {};
		cnst ::gpk::u2_t				iRow					= iIron / 2;
		cnst ::gpk::u2_t				iCol					= iIron % 2;
		iron.HalfSizes.SetAxis  (iAxis, ::SHIP_CRANE_BOX_HALF);
		iron.HalfSizes.SetOthers(iAxis, ::SHIP_CRANE_IRON_HALF);
		iron.Origin				= iron.HalfSizes;
		gpk_necs(iArmBaseBorder = engine.CreateBox(iron, "Crane Base Iron"));
	
		::gpk::n3f2_t				position				= {};
		position.SetAxis((iAxis + 1) % 3, (::SHIP_CRANE_BOX_HALF - SHIP_CRANE_IRON_HALF) * (iRow ? 1 : -1));
		position.SetAxis((iAxis + 2) % 3, (::SHIP_CRANE_BOX_HALF - SHIP_CRANE_IRON_HALF) * (iCol ? 1 : -1));
		engine.SetPosition(iArmBaseBorder, position);
		gpk_necs(engine.Entities.SetParent(iArmBaseBorder, iArmRoot));
	}
	rtrn iArmRoot;
}

sttc	::gpk::err_t	createShipCraneBar	(::gpk::SEngine & engine, ::gpk::vcs entityName = "Crane Bar") {
	// construct the arm itself
	::gpk::SParamsCylinderWall	bar					= {};
	bar.Radius				= {::SHIP_ARM_RADIUS, ::SHIP_ARM_RADIUS};
	bar.Height				= ::SHIP_ARM_LENGTH;
	::gpk::eid_t				iBar;
	gpk_necall(iBar = engine.CreateCylinder(bar, entityName), "entityName: '%s'", ::gpk::toString(entityName).begin());
	engine.SetOrientation(iBar, ::gpk::quatf32{1, 0, 0, 1}.Normalize());
	engine.SetPosition(iBar, {0, ::SHIP_CRANE_WHEEL_RADIUS * .5f, });
	rtrn iBar;
}

sttc	::gpk::err_t	createShipCraneWheel(::gpk::SEngine & engine, ::gpk::vcs entityName = "Crane Wheel") {
	// construct the arm itself
	::gpk::SParamsCylinderWall	wheel				= {};
	wheel.Radius			= ::gpk::dim2<::gpk::minmaxf2_t>(::SHIP_CRANE_WHEEL_RADIUS);
	wheel.Height			= ::SHIP_CRANE_WHEEL_HEIGHT;
	::gpk::eid_t				iWheel;
	gpk_necall(iWheel = engine.CreateCylinder(wheel, entityName), "entityName: '%s'", ::gpk::toString(entityName).begin());
	engine.SetOrientation(iWheel, ::gpk::quatf32{1, 0, 0, 1}.Normalize());
	rtrn iWheel;
}

sttc	::gpk::err_t	createShipCraneGrip	(::gpk::SEngine & engine, ::gpk::vcs entityName = "Crane Grip") {
	::gpk::eid_t				iShipRing; 
	{
		::gpk::SParamsTube			ring				= {};
		ring.Origin.y			= ::SHIP_GRIP_HEIGHT * .5f;
		ring.Height				= ::SHIP_GRIP_HEIGHT;
		ring.RadiusYMin			= ::SHIP_GRIP_RADIUS;
		ring.RadiusYMax			= ::SHIP_GRIP_RADIUS;
		ring.CellCount.x		= 32;

		gpk_necs(iShipRing = engine.CreateTube(ring, entityName));
	}
	{
		::gpk::SParamsCircle		energy				= {};
		energy.Radius			= ::SHIP_RING_RADIUS.Min;
		energy.Slices			= 32;

		::gpk::eid_t				iRingEnergy; 
		gpk_necs(iRingEnergy = engine.CreateDisc(energy, "Energy Disc"));
		engine.SetColorDiffuse(iRingEnergy, {.2f, .5f, 1, .25f});
		engine.Entities.SetParent(iRingEnergy, iShipRing);
	}
	engine.SetRotation(iShipRing, ::gpk::n3f2_t{0, ::gpk::f2_t(::gpk::math_pi * .25), -::gpk::f2_t(::gpk::math_pi_2 * .15f)});
	rtrn iShipRing; 
}

sttc	::gpk::err_t	createShipCrane		(::gpk::SEngine & engine) {
	::gpk::eid_t				iCrane; 
	{
		::gpk::SParamsSphere		sphere				= {};
		sphere.Radius			= ::SHIP_CORE_RADIUS;
		gpk_necs(iCrane = engine.CreateSphere(sphere, "Ship Crane"));
	}
	engine.SetColorDiffuse(iCrane, {.25f, 1, 1, .5f});
	{
		::gpk::eid_t				iBox;
		gpk_necs(iBox = ::createShipCraneBox(engine));	
		gpk_necs(engine.Entities.SetParent(iBox, iCrane));
	}
	stxp	::gpk::f2_t				OFFSET_CORNER		= ::SHIP_CRANE_BOX_HALF + ::SHIP_CRANE_IRON_HALF;
	for(::gpk::u2_t iArm = 0; iArm < 2; ++iArm) {
		cnst ::gpk::b8_t					isLeft				= (1 + iArm) % 2;
		if(isLeft)
			continue;

		::gpk::eid_t				iWheel;
		gpk_necs(iWheel = ::createShipCraneWheel(engine, isLeft ? ::gpk::vcs{"Ship Crane Wheel Left?"} : ::gpk::vcs{"Ship Crane Wheel Right?"}));
		::gpk::n3f2_t				barPosition			= {OFFSET_CORNER, -::SHIP_CRANE_BOX_HALF, OFFSET_CORNER * (isLeft ? -1 : 1)};
		engine.SetPosition(iWheel, barPosition);
		engine.SetRotation(iWheel, ::gpk::n3f2_t{0, 0, ::gpk::f2_t(::gpk::math_pi_2 * .15)});
		gpk_necs(engine.Entities.SetParent(iWheel, iCrane));

		::gpk::eid_t				iBar;	// Create bar
		gpk_necs(iBar = ::createShipCraneBar(engine, isLeft ? ::gpk::vcs{"Ship Crane Bar Left?"} : ::gpk::vcs{"Ship Crane Bar Right?"}));
		gpk_necs(engine.Entities.SetParent(iBar, iWheel));

		::gpk::eid_t				iGrip;	// Create bar
		gpk_necs(iGrip = ::createShipCraneGrip(engine, isLeft ? ::gpk::vcs{"Ship Crane Grip Left?"} : ::gpk::vcs{"Ship Crane Grip Right?"}));
		::gpk::n3f2_t				tubePosition			= {::SHIP_GRIP_RADIUS_MAX, ::SHIP_ARM_LENGTH, OFFSET_CORNER * (isLeft ? -1 : 1)};
		engine.SetPosition(iGrip, tubePosition);
		gpk_necs(engine.Entities.SetParent(iGrip, iBar));
	}
	rtrn iCrane; 
}

////static	::gpk::err_t	shipEngineCreate	(::gpk::SEngine & engine) {
////	::gpk::SParamsRing			ring			= {};
////	ring.Height				= .0005f;
////	ring.RadiusYMin.Max		*= .005f;
////	ring.RadiusYMin.Min		*= .005f;
////	ring.RadiusYMax.Max		*= .005f;
////	ring.RadiusYMax.Min		*= .005f;
////
////	::gpk::eid_t				iShipRing; 
////	gpk_necs(iShipRing = engine.CreateRing(ring));
////	engine.SetRotation(iShipRing, ::gpk::n3f2_t{0, float(::gpk::math_pi * .25),});
////	return iShipRing; 
////}

sttc	::gpk::err_t	shipCreate			(::ssg::SSiegeGame & world) { 
	gpk_necs(world.ShipCore = ::createShipCore(world.Engine));
	gpk_necs(world.ShipRing = ::createShipRing(world.Engine));
	cnst ::gpk::s2_t					armCount			= ::DEFAULT_ARM_COUNT;
	for(::gpk::u2_t iArm = 0; iArm < armCount; ++iArm) {
		::gpk::eid_t				iArmRoot			= ::createShipCrane(world.Engine);
		::gpk::n3f2_t				position			= {::SHIP_RING_RADIUS.Middle()};
		position.RotateY(::gpk::math_2pi * (1.0f / armCount) * iArm);
		world.Engine.SetOrientation(iArmRoot, ::gpk::quatf32{}.MakeFromEuler(0, -(::gpk::f2_t)::gpk::math_2pi * (1.0f / armCount) * iArm, 0).Normalize());
		world.Engine.SetPosition(iArmRoot, position);
		world.Engine.Entities.SetParent(iArmRoot, world.ShipCore);
	}
	
	world.Engine.SetPosition	(world.ShipCore, (world.Camera.Position * .95) + ::gpk::n3f2_t{-.005f});
	world.Engine.SetOrientation	(world.ShipCore, ::gpk::quatf32{}.MakeFromEuler(::gpk::math_pi_2 * .5, .25f, ::gpk::math_pi_2));
	world.Engine.Entities.SetParent(world.ShipRing, world.ShipCore);

	rtrn 0; 
}

::gpk::err_t			ssg::ssiegeGameSetup	(::ssg::SSiegeGame & world) {
	gpk_necs(::gpk::planetarySystemSetup(world.SolarSystem, world.Engine, "gpk_solar_system.json"));
	gpk_necs(::shipCreate(world));
	rtrn 0;
}

::gpk::err_t			ssg::ssiegeGameUpdate	(::ssg::SSiegeGame & world, ::gpk::vpobj<::ssg::EventSSiege> inputEvents, ::gpk::apobj<::ssg::EventSSiege> & outputEvents, ::gpk::f3_t secondsElapsed) {
	::gpk::FBool<::gpk::pobj<::ssg::EventSSiege> &, ::gpk::apobj<::ssg::EventSSiege> &>	funcHandleEvent 
		= [&world](::gpk::pobj<::ssg::EventSSiege> & _eventToProcess, ::gpk::apobj<::ssg::EventSSiege> & worldOutputEvents) { 
			if(!_eventToProcess)
				rtrn false;

			cnst ::ssg::EventSSiege	& eventToProcess		= *_eventToProcess;
			info_printf("%s", ::gpk::get_value_namep(eventToProcess.Type));

			::gpk::err_t			result			= 0; 
			switch(eventToProcess.Type) {
			CASE_SSG_EVENT(result, world, WORLD_EVENT, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, WORLD_ADMIN, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, ACT_SAILING, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, ACTION_CHAR, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, ACT_ENGINES, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, ACT_AIRSHIP, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, ACT_WHEELED, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, CLIENT_ASKS, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, WORLD_SETUP, worldOutputEvents); 
			CASE_SSG_EVENT(result, world, WORLD_VALUE, worldOutputEvents); 
			dflt: 
				gpk_warning_unhandled_event(eventToProcess); 
				break;
			}
			rtrn ::gpk::b8_t(result == 1);
		};

	inputEvents.for_each([&outputEvents, &funcHandleEvent](::gpk::pobj<::ssg::EventSSiege> & _eventToProcess){ 
		if(funcHandleEvent(_eventToProcess, outputEvents))
			_eventToProcess.clear();
	});

	gpk_necs(world.Engine.Update(secondsElapsed));


	rtrn 0;
}

::gpk::err_t			ssg::ssiegeGameDraw				
	( ::ssg::SSiegeGame			& world
	, ::gpk::rtbgra8d32			& backBuffer
	, cnst ::gpk::n3f2_t		& cameraPosition
	, cnst ::gpk::n3f2_t		& cameraTarget
	, cnst ::gpk::n3f2_t		& cameraUp
	, cnst ::gpk::minmaxf2_t	& nearFar
	) {
	::gpk::STimer				timer				= {};
	::gpk::SEngine				& engine			= world.Engine;

	gpk_necs(::gpk::drawScene(backBuffer.Color.View, backBuffer.DepthStencil.View, engine.Scene->RenderCache, *engine.Scene, cameraPosition, cameraTarget, cameraUp, nearFar));

	timer.Frame();
	info_printf("Render scene in %f seconds", timer.LastTimeSeconds);
	rtrn 0;
}
