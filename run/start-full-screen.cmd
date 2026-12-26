@echo off
rem Starts the game in a window that covers the whole screen.
rem The size of the picture is chosen in the game's video settings. If it is not the screen's own, the picture is made as large
rem as fits, without changing its shape. The main menu and the videos are always 4 to 3, with black at the sides.
rem Without a graphics card for the game to draw with, add: set SCOUNDREL_SOFTWARE=1
cd /d "%~dp0"
set SCOUNDREL_WINDOW=full
set SCOUNDREL_ENABLE_LOGFILE=1
start "" scoundrel.exe %*
