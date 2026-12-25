#include "gpk_enum.h"
#include "gpk_apod_serialize.h"

#ifndef GPK_GALAXY_HELL_ENTITY_H
#define GPK_GALAXY_HELL_ENTITY_H

nmsp ghg 
{
#pragma pack(push, 1)
	stct SGHEntity {
		::gpk::s2_t						Parent					= -1;
		::gpk::s2_t						Geometry				= -1;
		::gpk::s2_t						Transform				= -1;
		::gpk::s2_t						Image					= -1;
		::gpk::s2_t						Body					= -1;
	};
#pragma pack(pop)

	stct SEntitySystem {
		::gpk::apod<::ghg::SGHEntity>	Entities				= {};
		::gpk::aobj<::gpk::au2_t>		EntityChildren			= {};

		::gpk::err_t				Create					(cnst ::ghg::SGHEntity & newEntity, ::gpk::vcu2_t entityChildren = {})	{ EntityChildren.push_back(entityChildren); rtrn Entities.push_back(newEntity); }
		::gpk::err_t				Create					()																		{ Create({}); }

		::gpk::err_t				Save					(::gpk::au0_t & output) cnst { 
			gpk_necs(::gpk::saveView(output, Entities));
			for(::gpk::u2_t iEntity = 0; iEntity < Entities.size(); ++iEntity) 
				gpk_necall(::gpk::saveView(output, ::gpk::vcu2_t{EntityChildren[iEntity]}), "iEntity: %i", iEntity);
			info_printf("Saved %s, %i", "Entities"					, EntityChildren.size());
			rtrn 0; 
		}

		::gpk::err_t				Load					(::gpk::vcu0_t & input) { 
			gpk_necs(::gpk::loadView(input, Entities));
			gpk_necall(EntityChildren.resize(Entities.size()), "size: %i", Entities.size());
			for(::gpk::u2_t iEntity = 0; iEntity < Entities.size(); ++iEntity)
				gpk_necall(::gpk::loadView(input, EntityChildren[iEntity]), "iEntity: %i", iEntity);

			rtrn 0; 
		}		
		// 11 6688 8367
	};
}

#endif // GPK_GALAXY_HELL_ENTITY_H