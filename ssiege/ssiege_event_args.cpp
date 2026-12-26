#include "ssiege_event_args.h"

::gpk::err_t			ssg::printArgsEvent		(cnst ::ssg::SArgsEvent & eventArgs, ::gpk::b8_t debugOutput) {
	if(debugOutput)
		info_printf(
			"\nCoordSource  : " N3_F2
			"\nCoordTarget  : " N3_F2
			"\nIdSource     : %i"
			"\nIdTarget     : %i"
			"\nValue.AsInt  : %i"
			"\nValue.AsFloat: %f"
			"\nId           : %i"
			, gpk_xyz(eventArgs.CoordSource)
			, gpk_xyz(eventArgs.CoordTarget)
			, eventArgs.IdSource		
			, eventArgs.IdTarget		
			, eventArgs.Value.AsInt		
			, eventArgs.Value.AsFloat	
			, eventArgs.Id	
			);
	else
		printf(
			"\nCoordSource  : " N3_F2
			"\nCoordTarget  : " N3_F2
			"\nIdSource     : %i"
			"\nIdTarget     : %i"
			"\nValue.AsInt  : %i"
			"\nValue.AsFloat: %f"
			"\nId           : %i"
			, gpk_xyz(eventArgs.CoordSource)
			, gpk_xyz(eventArgs.CoordTarget)
			, eventArgs.IdSource		
			, eventArgs.IdTarget		
			, eventArgs.Value.AsInt		
			, eventArgs.Value.AsFloat	
			, eventArgs.Id	
			);
	rtrn 0;
}

::gpk::err_t			ssg::printArgsEvent		(cnst ::ssg::SArgsEvent & eventArgs, ::gpk::asc_t & output) {
	sc_t						temp	[1024]				= {};
	::gpk::sprintf_s(temp, 
		"\nCoordSource  : " N3_F2
		"\nCoordTarget  : " N3_F2
		"\nIdSource     : %i"
		"\nIdTarget     : %i"
		"\nValue.AsInt  : %i"
		"\nValue.AsFloat: %f"
		"\nId           : %i"
		, gpk_xyz(eventArgs.CoordSource)
		, gpk_xyz(eventArgs.CoordTarget)
		, eventArgs.IdSource		
		, eventArgs.IdTarget		
		, eventArgs.Value.AsInt		
		, eventArgs.Value.AsFloat	
		, eventArgs.Id	
		);
	gpk_necs(output.append_string(temp));
	rtrn 0;
}
