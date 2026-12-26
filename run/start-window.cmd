@echo off
rem Starts the game in a window and draws without the graphics card.
rem SCOUNDREL_SCALE makes the window that many times larger (1, 2 or 3).
cd /d "%~dp0"
set SCOUNDREL_WINDOW=1
set SCOUNDREL_SOFTWARE=1
set SCOUNDREL_SCALE=2
set SCOUNDREL_ENABLE_LOGFILE=1
start "" scoundrel.exe %*
