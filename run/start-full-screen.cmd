@echo off
rem Starts the rebuilt game in a window that covers the whole screen. dshim.dll takes DirectDraw's place there.
rem The size of the picture in the intro, the missions, the briefing room and the hangar is chosen in the game's video settings.
rem If it is not the screen's own, the picture is made as large as fits, without changing its shape. The other menus and the
rem videos are always 4 to 3, with black at the sides.
rem Without a graphics card for the game to draw with, add: set DSHIM_SOFTWARE=1
cd /d "%~dp0"
set DSHIM_FULL=1
set SCOUNDREL-WINDOW_ENABLE_LOGFILE=1
start "" scoundrel-window.exe %*
