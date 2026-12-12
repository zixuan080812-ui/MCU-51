@echo off
rem Keil C51 build entry: calls UV4 command line directly, bypassing the .NET helper
setlocal
set "PROJ=%~dp0.."
pushd "%PROJ%" >nul
set "UV4=D:\Apps\Keil5 C51\UV4\UV4.exe"
if not exist "%UV4%" (
  echo [ERROR] UV4.exe not found: %UV4%
  popd >nul
  exit /b 1
)
set "MODE=-b"
if /I "%~1"=="rebuild" set "MODE=-r"
"%UV4%" %MODE% project.uvproj -j0 -o Objects\build.log
set "RC=%ERRORLEVEL%"
popd >nul
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0fmtlog.ps1" "%PROJ%\Objects\build.log"
echo.
if %RC% GEQ 2 (
  echo   BUILD FAILED
  exit /b 1
)
echo   BUILD OK
exit /b 0
