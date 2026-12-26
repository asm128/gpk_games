#include "gpk_spaceship.h"
#include "gpk_weapon.h"
#include "gpk_galaxy_hell_entity.h"
#include "gpk_rigid_body.h"

#include "gpk_geometry_lh.h"
#include "gpk_model.h"
#include "gpk_engine.h"
#include "gpk_camera.h"
#include "gpk_img_color.h"
#include "gpk_view_n3.h"

#ifndef GPK_GALAXY_HELL_SHIPS_H
#define GPK_GALAXY_HELL_SHIPS_H

nmsp ghg
{
	enum CAMERA_MODE
		{ CAMERA_MODE_SKY			= 0
		, CAMERA_MODE_PERSPECTIVE
		, CAMERA_MODE_MAP
		, CAMERA_MODE_FOLLOW
		, CAMERA_MODE_FRONT
		, CAMERA_MODE_REAR
		, CAMERA_MODE_COUNT
		};

#pragma pack(push, 1)
	stct SShipSceneGlobal	{
		::gpk::m4f32			MatrixProjection	= {};
		::gpk::n3f2_t			LightVector			= {0, -12, 0};
		CAMERA_MODE				CameraMode			= CAMERA_MODE_PERSPECTIVE;

		::gpk::astatic<::gpk::SCameraPoints, ::ghg::CAMERA_MODE_COUNT>	
								Camera				= {};

		::gpk::err_t			CameraReset			() {
			Camera[CAMERA_MODE_SKY].Target		= {};
			Camera[CAMERA_MODE_SKY].Position	= {-0.000001f, 250, 0};
			//Camera[CAMERA_MODE_SKY].Up			= {0, 1, 0};

			Camera[CAMERA_MODE_MAP].Target		= {};
			Camera[CAMERA_MODE_MAP].Position	= {-0.000001f, 2500, 0};
			//Camera[CAMERA_MODE_MAP].Up			= {0, 1, 0};

			Camera[CAMERA_MODE_PERSPECTIVE].Target		= {};
			Camera[CAMERA_MODE_PERSPECTIVE].Position	= {-0.000001f, 220, 0};
			//Camera[CAMERA_MODE_PERSPECTIVE].Up		= {0, 1, 0};
			Camera[CAMERA_MODE_PERSPECTIVE].Position.RotateZ(::gpk::math_pi * .325);
			rtrn 0;
		}
	};
#pragma pack(pop)

	stct SShipScene {
		::ghg::SShipSceneGlobal				Global;
		::gpk::aobj<::gpk::SGeometryQuads>	Geometry		= {};
		::gpk::aobj<::gpk::img8bgra>		Image			= {};
		::gpk::apod<::gpk::m4f32>			Transforms		= {}; // Ope per entity

		::gpk::err_t						Save			(::gpk::au0_t & output) cnst { 
			gpk_necs(::gpk::savePOD		(output, Global));
			gpk_necs(::gpk::saveView	(output, Transforms));
			info_printf("Saved %s, %i", "Transforms"	, Transforms.size());
			rtrn 0; 
		}

		::gpk::err_t						Load			(::gpk::vcu0_t & input) { 
			gpk_necs(::gpk::loadPOD	(input, Global		));
			gpk_necs(::gpk::loadView(input, Transforms	));
			rtrn 0; 
		}
	};

	::gpk::err_t			getLightArrays
		( cnst ::gpk::n3f2_t	& modelPosition
		, cnst ::gpk::vn3f32	& lightPointsWorld
		, cnst ::gpk::a8bgra	& lightColorsWorld
		, ::gpk::an3f32			& lightPointsModel
		, ::gpk::a8bgra			& lightColorsModel
		);


	stct SShipManager  {
		::gpk::SSpaceshipManager	SpaceshipManager;
		::gpk::SWeaponManager		WeaponManager;

		::gpk::aeid					ShipCoreEntity		= {};
		::gpk::aeid					ShipPartEntity		= {};

		::gpk::SEngine				Engine;
		::ghg::SEntitySystem		EntitySystem		= {};
		::ghg::SShipScene			Scene				= {};

		::gpk::s2_t						Clear				()	{
			SpaceshipManager.Clear();
			WeaponManager.Clear();
			::gpk::clear(Scene.Transforms, ShipCoreEntity, ShipPartEntity);

			Engine.Integrator.Clear();
			Engine.Entities.clear();

			EntitySystem				= {};
			rtrn 0;
		}

		inln	::gpk::SBodyCenter&			GetShipPivot		(::gpk::u2_t indexShip)				{ rtrn Engine.Integrator.Centers[EntitySystem.Entities[ShipCoreEntity[indexShip]].Body]; }
		inln	cnst ::gpk::SBodyCenter&	GetShipPivot		(::gpk::u2_t indexShip)		cnst	{ rtrn Engine.Integrator.Centers[EntitySystem.Entities[ShipCoreEntity[indexShip]].Body]; }

		inln	::gpk::n3f2_t&				GetShipPosition		(::gpk::u2_t indexShip)				{ rtrn GetShipPivot(indexShip).Position; }
		inln	cnst ::gpk::n3f2_t&			GetShipPosition		(::gpk::u2_t indexShip)		cnst	{ rtrn GetShipPivot(indexShip).Position; }

		::gpk::err_t						GetShipPosition		(::gpk::u2_t iShip, ::gpk::n3f2_t & output) cnst { output = GetShipPosition(iShip); rtrn 0; }
		
		::gpk::SBodyCenter&					GetOrbiterTransform	(::gpk::u2_t iPart)		{ rtrn Engine.Integrator.Centers[EntitySystem.Entities[ShipPartEntity[iPart] + 1].Body]; }
		::gpk::SBodyForces&					GetShipOrbiterForces(::gpk::u2_t iPart)		{ rtrn Engine.Integrator.Forces [EntitySystem.Entities[ShipPartEntity[iPart] + 1].Body]; }


		::gpk::err_t				Save				(::gpk::au0_t & output)	cnst	{ 
			gpk_necs(SpaceshipManager.Save(output));
			gpk_necs(WeaponManager.Save(output));

			gpk_necs(::gpk::saveView(output, ShipCoreEntity));
			gpk_necs(::gpk::saveView(output, ShipPartEntity));
		
			gpk_necs(Engine.Save(output));

			gpk_necs(EntitySystem	.Save(output));
			gpk_necs(Scene			.Save(output));
			rtrn 0; 
		}
		::gpk::err_t				Load				(::gpk::vcu0_t & input) { 
			gpk_necs(SpaceshipManager.Load(input));
			gpk_necs(WeaponManager.Load(input));

			gpk_necs(::gpk::loadView(input, ShipCoreEntity));
			gpk_necs(::gpk::loadView(input, ShipPartEntity));

			gpk_necs(Engine.Load(input));

			gpk_necs(EntitySystem	.Load(input));
			gpk_necs(Scene			.Load(input));
			rtrn 0; 
		}
	};

}

#endif // GPK_GALAXY_HELL_SHIPS_H