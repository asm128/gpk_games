#include "gpk_cyoa.h"
#include "gpk_io.h"

#define superp(format, ...) printf(format "\n", __VA_ARGS__)

static	::gpk::error_t	fileSize		(FILE* fp) {
	::gpk::u2_t					position		= (::gpk::u2_t)ftell(fp);
	fseek(fp, 0, SEEK_END);
	::gpk::u2_t					lastPosition	= (::gpk::u2_t)ftell(fp);
	fseek(fp, position, SEEK_SET);
	return (::gpk::s2_t)lastPosition;
}

static	::gpk::error_t	splitLines		(const ::gpk::asc_t & pageBytes, ::gpk::aobj<::gpk::asc_t> & pageLines) {
	pageLines.clear();
	::gpk::u2_t					lastOffset		= 0;
	for(::gpk::u2_t iOffset = 0; iOffset < pageBytes.size(); ++iOffset) {
		if(pageBytes[iOffset] == '\n') {
			::gpk::vcsc_t					lineToPush		= {};
			pageBytes.slice(lineToPush, lastOffset, iOffset - lastOffset + 1);
			pageLines.push_back(lineToPush);
			lastOffset				= ++iOffset;
		}
	}
	if(pageBytes.size() > lastOffset) {
		::gpk::vcsc_t					vline			= {};
		pageBytes.slice(vline, lastOffset, lastOffset + 1);

		::gpk::asc_t				lineToPush		= vline;
		lineToPush.append_string("\n");
		pageLines.push_back(lineToPush);
	}
	return 0;
}

tplt <tpnm _tCell>
static	::gpk::error_t	reverse			(_tCell* elements, ::gpk::u2_t elementCount)	 {
	for(::gpk::u2_t i = 0, swapCount = elementCount / 2; i < swapCount; ++i) {
		_tCell						old				= elements[i];
		elements[i]				= elements[elementCount - 1 - i];
		elements[elementCount - 1 - i]	= old;
	}
	return 0;
}

static	::gpk::error_t	loadLines		(::gpkg::SPage & page, const ::gpk::aachar & pageLines) {
	page.TextLines			= pageLines;
	page.PageJumps			= {};
	for(::gpk::s2_t iLine = (::gpk::s2_t)page.TextLines.size() - 1; iLine >= 0; --iLine) {
		::gpk::asc_t				& currentLine	= page.TextLines[iLine];
		::gpk::vcsc_t					trimmed;
		::gpk::trim(trimmed, currentLine);
		currentLine				= trimmed;
		if(currentLine.size() <= 2 && 0 == page.PageJumps.size()) {
			page.TextLines.pop_back();
			continue;
		}

		::gpk::u2_t					jumpIndex		= atoi(currentLine.begin());
		if(0 == jumpIndex && currentLine[0] != '0') {
			break;
		}
		page.PageJumps.push_back({currentLine, jumpIndex});
		page.TextLines.pop_back();
	}


	::reverse(&page.PageJumps[0], (::gpk::u2_t)page.PageJumps.size());
	return 0;
}

::gpk::error_t			gpkg::loadPage	(const sc_t* folderName, gpkg::SPage & page, ::gpk::u2_t pageIndex) {
	sc_t						fileName[4096]	= {};
	sprintf_s(fileName, "%s/%u.txt", folderName, pageIndex);
	FILE						* fp			= 0;
	if(::gpk::fopen_s(&fp, fileName, "rb")) {
		return -1;
	}

	::gpk::s2_t							textSize		= fileSize(fp);
	::gpk::asc_t				pageBytes;
	pageBytes.resize(textSize);
	fread(&pageBytes[0], 1, textSize, fp);
	fclose(fp);	

	::gpk::aachar				pageLines;
	::splitLines(pageBytes, pageLines);
	::loadLines(page, pageLines);
	return 0;
}

::gpk::s2_t						gpkg::validJump	(const ::gpk::aobj<gpkg::SJump> & jumps, ::gpk::u2_t indexToTest) {
	for(::gpk::u2_t iJump = 0; iJump < jumps.size(); ++iJump) {
		if(jumps[iJump].Jump == indexToTest)
			return iJump;
	}
	return -1;
}

