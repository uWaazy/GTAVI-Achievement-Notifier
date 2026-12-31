@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1
call :compile
set "result=%errorlevel%"
popd
if not "%result%"=="0" echo [ERROR] Build failed with exit code %result%.
if /i "%~1"=="nopause" exit /b %result%

rem Explorer runs a single quoted batch file under cmd /c.
setlocal EnableDelayedExpansion
set "buildLaunch=!cmdcmdline!"
set buildLaunch | "%SystemRoot%\System32\findstr.exe" /i /r /c:" /c .*build\.bat[^a-z0-9]*$" >nul && pause
exit /b %result%

:compile
set "VSDIR="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo [ERROR] vswhere.exe not found. Please install Visual Studio Build Tools C++.
    exit /b 1
)
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if "%VSDIR%"=="" (
    echo [ERROR] MSVC x64 toolset not found.
    exit /b 1
)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b %errorlevel%
if not exist "build" mkdir "build"
if not exist "dist\mods" mkdir "dist\mods"
cl /nologo /O2 /MT /EHsc /utf-8 /std:c++17 /W3 /LD src\main.cpp /Fo:build\main.obj /Fe:dist\mods\rage9_ach_notifier.dll user32.lib gdi32.lib gdiplus.lib psapi.lib winmm.lib /link /IMPLIB:build\notifier.lib
if errorlevel 1 exit /b %errorlevel%
echo [OK] Built: dist\mods\rage9_ach_notifier.dll
if not exist "dist\plugins" mkdir "dist\plugins"
cl /nologo /O2 /MT /EHsc /utf-8 /std:c++17 /W3 /LD /Isrc\vise src\vise_pause.cpp /Fo:build\vise_pause.obj /Fe:dist\plugins\gtavi_achievements.asi user32.lib /link /IMPLIB:build\vise_pause.lib
if errorlevel 1 exit /b %errorlevel%
echo [OK] Built: dist\plugins\gtavi_achievements.asi
exit /b 0
