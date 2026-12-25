#include "gpk_pool_shader.h"
#include "gpk_engine_shader.h"
#include "gpk_raster_lh.h"

usng ::gpk::get_value_namep, ::gpk::get_enum_namep, ::gpk::failed;
GPK_USING_TYPEINT();

stxp	::gpk::f2_t						LIGHT_FACTOR_AMBIENT			= .025f;
stxp	::gpk::f2_t						LIGHT_FACTOR_SPECULAR_POWER		= 30.0f;
stxp	::gpk::bgra8				PIXEL_BLACK_NUMBER				= ::gpk::bgra{0, 0, 0, 255};

::gpk::err_t							d1p::psTableCloth
	( cnst ::gpk::SEngineSceneConstants	& constants
	, cnst ::gpk::SPSIn					& inPS
	, ::gpk::bgra							& outputPixel
	) { 
	cnst ::gpk::n3f2_t							lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::gpk::rgbaf							diffuse						= ::gpk::lightCalcDiffuse(::gpk::DARKGREEN, inPS.WeightedNormal, lightVecW);
	outputPixel								= ::gpk::rgbaf(diffuse).Clamp();
	rtrn 0; 
}

::gpk::err_t							d1p::psTableCushion
	( cnst ::gpk::SEngineSceneConstants	& constants
	, cnst ::gpk::SPSIn					& inPS
	, ::gpk::bgra							& outputPixel
	) { 
	cnst ::gpk::n3f2_t							lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::gpk::rgbaf							diffuse						= ::gpk::lightCalcDiffuse(::gpk::DARKGREEN, inPS.WeightedNormal, lightVecW);
	outputPixel								= ::gpk::rgbaf(diffuse).Clamp();
	rtrn 0; 
}

::gpk::err_t							d1p::psPocket
	( cnst ::gpk::SEngineSceneConstants	& constants
	, cnst ::gpk::SPSIn					& inPS
	, ::gpk::bgra							& outputPixel
	) { 
	cnst ::gpk::n3f2_t							lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::gpk::rgbaf							diffuse						= ::gpk::lightCalcDiffuse(::gpk::DARKGRAY, inPS.WeightedNormal, lightVecW);
	outputPixel								= ::gpk::rgbaf(diffuse).Clamp();
	rtrn 0; 
}

::gpk::err_t							d1p::psStick
	( cnst ::gpk::SEngineSceneConstants	& constants
	, cnst ::gpk::SPSIn					& inPS
	, ::gpk::bgra							& outputPixel
	) { 
	::gpk::rgbaf								materialcolor				= ::gpk::BROWN + (::gpk::ORANGE * .5f);
	cnst ::gpk::n3f2_t							lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::gpk::rgbaf							diffuse						= ::gpk::lightCalcDiffuse(materialcolor, inPS.WeightedNormal, lightVecW);
	cnst ::gpk::rgbaf							ambient						= materialcolor * ::LIGHT_FACTOR_AMBIENT;

	outputPixel								= ::gpk::rgbaf(ambient + diffuse).Clamp();
	rtrn 0; 
}


::gpk::err_t							d1p::psBallCue				
	( cnst ::gpk::SEngineSceneConstants	& constants
	, cnst ::gpk::SPSIn					& inPS
	, ::gpk::bgra							& outputPixel
	) { 
	::gpk::n2f2_t									relativeToCenter			= ::gpk::n2f2_t{inPS.WeightedUV.x, inPS.WeightedUV.y} - ::gpk::n2f2_t{.5f, .5f};
	relativeToCenter.x						*= 2;

	cnst ::gpk::bgra							surfacecolor				
		= ((::gpk::n2f2_t{ 0.0f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::gpk::RED 
		: ((::gpk::n2f2_t{ 1.0f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::gpk::RED 
		: ((::gpk::n2f2_t{-1.0f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::gpk::RED 
		: ((::gpk::n2f2_t{ 0.5f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::gpk::RED 
		: ((::gpk::n2f2_t{-0.5f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::gpk::RED 
		: (( 0.5f - relativeToCenter.y) <  .05f) ? ::gpk::RED 
		: ((-0.5f - relativeToCenter.y) > -.05f) ? ::gpk::RED 
		: ::gpk::WHITE;
	::gpk::rgbaf								materialcolor				= surfacecolor;		
	cnst ::gpk::n3f2_t							lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::gpk::rgbaf							specular					= ::gpk::lightCalcSpecular(constants.CameraPosition, ::LIGHT_FACTOR_SPECULAR_POWER, gpk::WHITE, ::gpk::WHITE, inPS.WeightedPosition, inPS.WeightedNormal, lightVecW);
	cnst ::gpk::rgbaf							diffuse						= ::gpk::lightCalcDiffuse(materialcolor, inPS.WeightedNormal, lightVecW);
	cnst ::gpk::rgbaf							ambient						= materialcolor * ::LIGHT_FACTOR_AMBIENT;

	outputPixel								= (0 == surfacecolor.g) ? ::gpk::RED : ::gpk::rgbaf(ambient + diffuse + specular).Clamp();
	rtrn 0; 
}

::gpk::err_t							d1p::psBallSolid				
	( cnst ::gpk::SEngineSceneConstants	& constants
	, cnst ::gpk::SPSIn					& inPS
	, ::gpk::bgra							& outputPixel
	) { 
	cnst ::gpk::n2u2_t						& surfaceSize				= inPS.Surface.metrics();
	::gpk::n2f2_t									relativeToCenter			= ::gpk::n2f2_t{inPS.WeightedUV.x, inPS.WeightedUV.y} - ::gpk::n2f2_t{.5f, .5f};
	relativeToCenter.x						*= 2;

	::gpk::rgbaf								materialColor;
	::gpk::b8_t										shade						= false;
	::gpk::f2_t										ambientFactor				= ::LIGHT_FACTOR_AMBIENT;
	if((::gpk::n2f2_t{0.0f, 0.0f} - relativeToCenter).LengthSquared() >= .0225f) {
		materialColor							= inPS.Material.Color.Diffuse;
		shade									= true;
	}
	else {
		cnst ::gpk::n2u2_t							fetchCoord					= 
			{ (::gpk::u2_t)(relativeToCenter.x * 2.f * surfaceSize.x + surfaceSize.x / 2)
			, (::gpk::u2_t)(relativeToCenter.y * 4.f * surfaceSize.y + surfaceSize.y / 2)
			};
		cnst ::gpk::bgra							surfacecolor				= inPS.Surface
			[fetchCoord.y % surfaceSize.y]
			[fetchCoord.x % surfaceSize.x]
			;
		if(surfacecolor != PIXEL_BLACK_NUMBER) {
			materialColor							= ::gpk::WHITE;
			shade									= rand() % 2;
			ambientFactor							= .65f;
		}
		else {
			materialColor							= gpk::BLACK;
			shade									= true;
		}
	}

	if(shade) {
		cnst ::gpk::n3f2_t							lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
		::gpk::f3_t										diffuseFactor				= inPS.WeightedNormal.Dot(lightVecW);
		if(diffuseFactor < 0) {
			ambientFactor							+= (rand() % 256) / 255.0f * ::gpk::f2_t(diffuseFactor) * -.25f;
			materialColor							= (materialColor * ambientFactor).Clamp();
		}
		else {
			cnst ::gpk::rgbaf							specular					= ::gpk::lightCalcSpecular(constants.CameraPosition, ::LIGHT_FACTOR_SPECULAR_POWER, gpk::WHITE, ::gpk::WHITE, inPS.WeightedPosition, inPS.WeightedNormal, lightVecW);
			cnst ::gpk::rgbaf							diffuse						= materialColor * ::gpk::max(0.0, diffuseFactor);
			cnst ::gpk::rgbaf							ambient						= materialColor * ambientFactor;
			materialColor							= ::gpk::rgbaf(ambient + diffuse + specular).Clamp();
		}
	}
	outputPixel								= materialColor;
	rtrn 0; 
}

::gpk::err_t							d1p::psBallStripped			
	( cnst ::gpk::SEngineSceneConstants	& constants
	, cnst ::gpk::SPSIn					& inPS
	, ::gpk::bgra							& outputPixel
	) { 
	cnst ::gpk::n2u2_t							& surfaceSize				= inPS.Surface.metrics();
	::gpk::n2f2_t									relativeToCenter			= ::gpk::n2f2_t{inPS.WeightedUV.x, inPS.WeightedUV.y} - ::gpk::n2f2_t{.5f, .5f};
	relativeToCenter.x						*= 2;

	::gpk::rgbaf								materialColor;
	::gpk::b8_t										shade						= false;
	::gpk::f2_t										ambientFactor				= ::LIGHT_FACTOR_AMBIENT;
	if((::gpk::n2f2_t{0.0f, 0.0f} - relativeToCenter).LengthSquared() >= .0225f) {
		materialColor							
			= (relativeToCenter.y >  .20f) ? ::gpk::WHITE
			: (relativeToCenter.y < -.20f) ? ::gpk::WHITE
			: inPS.Material.Color.Diffuse
			;
		shade									= true;
	}
	else {
		cnst ::gpk::n2u2_t							fetchCoord					= 
			{ (::gpk::u2_t)(relativeToCenter.x * 2.f * surfaceSize.x + surfaceSize.x / 2)
			, (::gpk::u2_t)(relativeToCenter.y * 4.f * surfaceSize.y + surfaceSize.y / 2)
			};
		cnst ::gpk::bgra							surfacecolor				= inPS.Surface
			[fetchCoord.y % surfaceSize.y]
			[fetchCoord.x % surfaceSize.x]
			;

		if(surfacecolor != PIXEL_BLACK_NUMBER) {
			materialColor							= ::gpk::WHITE;
			shade									= rand() % 2;
			ambientFactor							= .65f;
		}
		else {
			materialColor							= ::gpk::BLACK;
			shade									= true;
		} 
	}
	if(shade) {
		cnst ::gpk::n3f2_t							lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
		::gpk::f3_t										diffuseFactor				= inPS.WeightedNormal.Dot(lightVecW);
		if(diffuseFactor < 0) {
			ambientFactor							+= (rand() % 256) * (1.0f / 255) * ::gpk::f2_t(diffuseFactor) * -.25f;
			materialColor							= (materialColor * ambientFactor).Clamp();
		}
		else {
			cnst ::gpk::rgbaf							specular					= ::gpk::lightCalcSpecular(constants.CameraPosition, ::LIGHT_FACTOR_SPECULAR_POWER, gpk::WHITE, ::gpk::WHITE, inPS.WeightedPosition, inPS.WeightedNormal, lightVecW);
			cnst ::gpk::rgbaf							diffuse						= materialColor * ::gpk::max(0.0, diffuseFactor);
			cnst ::gpk::rgbaf							ambient						= materialColor * ambientFactor;
			materialColor							= ::gpk::rgbaf(ambient + diffuse + specular).Clamp();
		}
	}
	outputPixel									= materialColor;
	rtrn 0; 
}
