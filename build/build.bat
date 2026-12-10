@echo off
setlocal
cd /d "%~dp0\.."
if not exist work mkdir work
if not exist dist mkdir dist
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul
if errorlevel 1 exit /b %errorlevel%
cl /nologo /TC /utf-8 /O2 /W4 /wd4201 /Fo:work\ /Fe:dist\FastVideoPlayer.exe src\player.c /link /SUBSYSTEM:WINDOWS
exit /b %errorlevel%
