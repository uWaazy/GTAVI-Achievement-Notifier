@echo off
setlocal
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
if not exist "build" mkdir "build"
if not exist "dist\mods" mkdir "dist\mods"
cl /nologo /O2 /MT /EHsc /utf-8 /std:c++17 /W3 /LD src\main.cpp /Fo:build\main.obj /Fe:dist\mods\rage9_ach_notifier.dll user32.lib gdi32.lib gdiplus.lib psapi.lib winmm.lib
if errorlevel 1 exit /b 1
echo [OK] Built: dist\mods\rage9_ach_notifier.dll
endlocal
