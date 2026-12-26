# Linux solution entry point, mirroring gpk_games.sln.
SolutionProjects := galaxy_hell_win32 galaxy_hell llc cyoa cyoa_console mine_hell tictactoe zlibvc gpk_engine ssiege ssiege.win32 ssiege.server.win32 ssiege.client.win32 chess test_gpk_json test_gpk_png
include ../gpk/Makefile

$(eval $(call Project,galaxy_hell,gpk_games/galaxy_hell,StaticLibrary,,,))
$(eval $(call Project,galaxy_hell_win32,gpk_games/galaxy_hell_win32,Application,galaxy_hell llc zlibvc gpk_engine,galaxy_hell gpk_engine llc zlibvc,$(BundleDir)/gpk_games/galaxy_hell))
$(eval $(call Project,cyoa,gpk_games/cyoa,StaticLibrary,,,))
$(eval $(call Project,cyoa_console,gpk_games/cyoa_console,Application,,,))
$(eval $(call Project,mine_hell,gpk_games/mine_hell,StaticLibrary,,,))
$(eval $(call Project,tictactoe,gpk_games/tictactoe,StaticLibrary,,,))
$(eval $(call Project,ssiege,gpk_games/ssiege,StaticLibrary,,,))
$(eval $(call Project,ssiege.win32,gpk_games/ssiege.win32,Application,ssiege llc zlibvc gpk_engine,ssiege gpk_engine llc zlibvc,$(BundleDir)/gpk_games/ssiege))
$(eval $(call Project,ssiege.server.win32,gpk_games/ssiege.server.win32,Application,ssiege llc zlibvc gpk_engine,ssiege gpk_engine llc zlibvc,$(BundleDir)/gpk_games/ssiege))
$(eval $(call Project,ssiege.client.win32,gpk_games/ssiege.client.win32,Application,ssiege llc zlibvc gpk_engine,ssiege gpk_engine llc zlibvc,$(BundleDir)/gpk_games/ssiege))
$(eval $(call Project,chess,gpk_games/chess,StaticLibrary,llc zlibvc gpk_engine,,))
$(eval $(call Project,test_gpk_json,gpk_games/test_gpk_json,Application,llc zlibvc,llc zlibvc,))
$(eval $(call Project,test_gpk_png,gpk_games/test_gpk_png,Application,llc zlibvc,llc zlibvc,))
