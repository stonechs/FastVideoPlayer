@echo off
setlocal
cd /d "%~dp0\.."
if not exist work mkdir work
if not exist dist mkdir dist
set /p APP_VERSION=<VERSION
if not defined APP_VERSION (
    echo VERSION file is empty.
    exit /b 2
)
set "DIST_DIR=dist\V%APP_VERSION%"
if not exist "%DIST_DIR%" mkdir "%DIST_DIR%"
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
set "SDK_RC=%WindowsSdkDir%bin\%WindowsSDKVersion%x64\rc.exe"
if not exist "%SDK_RC%" (
    echo Windows SDK resource compiler not found: "%SDK_RC%"
    exit /b 2
)
"%SDK_RC%" /nologo /I src /fo work\appicon.res src\appicon.rc
if errorlevel 1 exit /b %errorlevel%
if not exist work\x64 mkdir work\x64
set "CVTRES=%VCToolsInstallDir%bin\Hostx64\x64\cvtres.exe"
if not exist "%CVTRES%" (
    echo Visual C++ resource converter not found: "%CVTRES%"
    exit /b 2
)
"%CVTRES%" /MACHINE:X64 /OUT:work\x64\appicon.obj work\appicon.res
if errorlevel 1 exit /b %errorlevel%
clang-cl.exe -fuse-ld=lld /nologo /TC /utf-8 /MD /EHs-c- /clang:-Oz /clang:-Wno-missing-field-initializers /clang:-Wno-missing-braces /clang:-Wno-unused-const-variable /clang:-Wno-unused-but-set-variable /Gy /Gw /W4 /wd4201 /Fo:work\x64\ /Fe:"%DIST_DIR%\FastVideoPlayer.exe" src\player.c /link work\x64\appicon.obj /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF /INCREMENTAL:NO /FIXED /DYNAMICBASE:NO /MANIFEST:NO /MERGE:.pdata=.rdata /MERGE:.fptable=.rdata /MERGE:_RDATA=.rdata
if errorlevel 1 exit /b %errorlevel%

set "GNU_SYSROOT=D:\tools\winlibs-i686\toolchain\mingw32"
if not exist "%LLVM_BIN%\clang.exe" (
    echo LLVM clang.exe not found: "%LLVM_BIN%\clang.exe"
    exit /b 2
)
if not exist "%GNU_SYSROOT%\bin\ld.exe" (
    echo WinLibs i686 GNU ld not found: "%GNU_SYSROOT%\bin\ld.exe"
    exit /b 2
)
if not exist work\x86-msvcrt mkdir work\x86-msvcrt
"%GNU_SYSROOT%\bin\windres.exe" -Isrc src\appicon.rc -O coff -o work\x86-msvcrt\appicon-windres.o
if errorlevel 1 exit /b %errorlevel%
"%GNU_SYSROOT%\bin\objcopy.exe" --add-symbol __mp4_resource_root=.rsrc:0,global work\x86-msvcrt\appicon-windres.o work\x86-msvcrt\appicon.o
if errorlevel 1 exit /b %errorlevel%
clang.exe --target=i686-w64-windows-gnu --sysroot="%GNU_SYSROOT%" -B "%GNU_SYSROOT%\bin" -include src\mp4_gnu_compat.h -Oz -DNDEBUG -march=i686 -mtune=generic -ffunction-sections -fdata-sections -fno-stack-protector -fno-unwind-tables -fno-asynchronous-unwind-tables -mwindows -nostartfiles -nostdlib src\player.c src\mp4_x86_entry.c src\mp4_msvcrt_format.c work\x86-msvcrt\appicon.o -o "%DIST_DIR%\FastVideoPlayer-x86-msvcrt.exe" -Wl,-e,_FastVideoPlayerEntry@0 -Wl,--undefined=__mp4_resource_root -Wl,--gc-sections -Wl,--strip-all -Wl,--disable-dynamicbase -Wl,--disable-reloc-section -ld3d11 -ldxgi -ldcomp -ld2d1 -ldwrite -lgdi32 -luser32 -lkernel32 -lcomctl32 -lcomdlg32 -lole32 -lshlwapi -ladvapi32 -lshell32 -lmfplat -lmf -lmfuuid -ldwmapi -luuid -lmsvcrt-os -lgcc
if errorlevel 1 exit /b %errorlevel%
exit /b 0
