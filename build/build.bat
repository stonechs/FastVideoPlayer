@echo off
setlocal
cd /d "%~dp0\.."
if not exist work mkdir work
if not exist dist mkdir dist
set "LLVM_BIN=%LOCALAPPDATA%\Programs\LLVM\bin"
if not exist "%LLVM_BIN%\clang-cl.exe" (
    echo LLVM clang-cl not found: "%LLVM_BIN%\clang-cl.exe"
    exit /b 2
)
if not exist "%LLVM_BIN%\lld-link.exe" (
    echo LLVM lld-link not found: "%LLVM_BIN%\lld-link.exe"
    exit /b 2
)
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul
if errorlevel 1 exit /b %errorlevel%
set "PATH=%LLVM_BIN%;%PATH%"
if not exist work\x64 mkdir work\x64
clang-cl.exe -fuse-ld=lld /nologo /TC /utf-8 /MD /EHs-c- /clang:-Oz /clang:-Wno-missing-field-initializers /clang:-Wno-missing-braces /clang:-Wno-unused-const-variable /clang:-Wno-unused-but-set-variable /Gy /Gw /W4 /wd4201 /Fo:work\x64\ /Fe:dist\FastVideoPlayer.exe src\player.c /link /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF /INCREMENTAL:NO /FIXED /DYNAMICBASE:NO /MANIFEST:NO /MERGE:.pdata=.rdata /MERGE:.fptable=.rdata /MERGE:_RDATA=.rdata
if errorlevel 1 exit /b %errorlevel%

call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86 >nul
if errorlevel 1 exit /b %errorlevel%
if not exist work\x86 mkdir work\x86
clang-cl.exe --target=i686-pc-windows-msvc -fuse-ld=lld /nologo /TC /utf-8 /MD /EHs-c- /clang:-Oz /clang:-Wno-missing-field-initializers /clang:-Wno-missing-braces /clang:-Wno-unused-const-variable /clang:-Wno-unused-but-set-variable /Gy /Gw /W4 /wd4201 /Fo:work\x86\ /Fe:dist\FastVideoPlayer-x86.exe src\player.c /link /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF /INCREMENTAL:NO /FIXED /DYNAMICBASE:NO /MANIFEST:NO /MERGE:.pdata=.rdata /MERGE:.fptable=.rdata /MERGE:_RDATA=.rdata
exit /b %errorlevel%
