#include "../../gpk/llc/gpk_platform_globals.h"
#include <emscripten/val.h>
#include <emscripten.h>

usng emscripten::val;

// Use thread_local when you want to retrieve & cache a global JS variable once per thread.
thread_local cnst val document = val::global("document");

// …
//val canvas = val::global("document").call<val>("createElement", val("canvas"));
::gpk::s2_t main() {
  val canvas = document.call<val>("getElementById", val("canvas"));
  val ctx = canvas.call<val>("getContext", val("2d"));
  ctx.set("fillStyle", "green");
  ::gpk::s2_t startX = 0;
  ::gpk::s2_t startY = 0;
  while(true) {
	  startX += 1;
	  startY += 2;
	  ctx.call<void>("fillRect", startX, startY, 150, 100);
	  emscripten_sleep(10);
  }
}
