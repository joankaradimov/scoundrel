@echo off
rem Starts the rebuilt game in a window. dshim.dll takes DirectDraw's place there and draws without the graphics card.
rem DSHIM_SCALE makes the window that many times larger (1, 2 or 3).
cd /d "%~dp0"
set DSHIM_SOFTWARE=1
set DSHIM_SCALE=2
set SCOUNDREL-WINDOW_ENABLE_LOGFILE=1
start "" scoundrel-window.exe %*
