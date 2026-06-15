@echo off
chcp 65001 >nul 2>&1
setlocal
set GPP=C:\Qt\Tools\mingw1310_64\bin\g++.exe
if not exist "%GPP%" set GPP=C:\msys64\ucrt64\bin\g++.exe
for %%I in ("%GPP%") do set "MINGW_BIN=%%~dpI"
set "PATH=%MINGW_BIN%;%PATH%"
if not exist build\mizhen_tests.exe (
    echo [ERROR] mizhen_tests.exe not found. Run build.bat first.
    exit /b 1
)
build\mizhen_tests.exe
exit /b %ERRORLEVEL%
