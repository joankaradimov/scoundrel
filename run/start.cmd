@echo off
rem Starts the rebuilt game full screen from this folder. The setting is the one Windows keeps for GOG's copy: it is meant to allow 16-bit color.
cd /d "%~dp0"
set __COMPAT_LAYER=DWM8And16BitMitigation
set SCOUNDREL_ENABLE_LOGFILE=1
start "" scoundrel.exe %*
