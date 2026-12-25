#include "gpk_array.h"
#include "gpk_array_static.h"

#ifndef RGB_CYOA_H_28930749823
#define RGB_CYOA_H_28930749823

nmsp gpkg 
{
	GPK_USING_TYPEINT();

	stct SJump {
		::gpk::asc_t				Text;
		::gpk::u2_t					Jump;
	};

	stct SPage {
		::gpk::aachar				TextLines;
		::gpk::aobj<::gpkg::SJump>	PageJumps;
	};

	stct SGame {
		::gpk::aobj<::gpkg::SPage>	Pages				= {};
		::gpk::u2_t					CurrentPage			= 0;

		::gpk::astatic<sc_t, 4096>	StoryFolder			= "test_story";
	};

	::gpk::err_t				loadPage			(sc_c * folderName, ::gpkg::SPage & page, ::gpk::u2_t pageIndex);
	::gpk::err_t				validJump			(cnst ::gpk::aobj<::gpkg::SJump> & jumps, ::gpk::u2_t indexToTest);
} 

#endif