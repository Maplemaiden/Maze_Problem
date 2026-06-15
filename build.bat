@echo off
chcp 65001 >nul 2>&1
setlocal
set GPP=C:\Qt\Tools\mingw1310_64\bin\g++.exe
if not exist "%GPP%" set GPP=C:\msys64\ucrt64\bin\g++.exe
for %%I in ("%GPP%") do set "MINGW_BIN=%%~dpI"
set "PATH=%MINGW_BIN%;%PATH%"
if not exist "%GPP%" (
    echo 未找到 g++，请安装 MinGW 或 MSYS2 并修改 build.bat 中的路径。
    exit /b 1
)

if not exist build mkdir build
if not exist data\save mkdir data\save
if not exist data\replay mkdir data\replay

set FLAGS=-std=c++17 -Wall -Wextra -Isrc -static
set CORE=src/core/Code.cpp src/core/Cell.cpp src/core/Piece.cpp src/core/Board.cpp src/core/ScoreBoard.cpp src/core/TurnManager.cpp src/core/Player.cpp src/core/Game.cpp
set IO=src/io/ConfigManager.cpp src/io/SaveManager.cpp src/io/RecordManager.cpp src/io/ReplayLogger.cpp
set AI=src/ai/AIStrategy.cpp

"%GPP%" %FLAGS% -o build/mizhen_tests.exe tests/test_main.cpp %CORE% %IO% %AI%
if errorlevel 1 exit /b 1

"%GPP%" %FLAGS% -o build/mizhen_app.exe src/main.cpp %CORE% %IO% %AI% src/view/ConsoleView.cpp
if errorlevel 1 exit /b 1

echo.
echo [OK] Build succeeded.
echo      Run tests:  build\mizhen_tests.exe
echo      Run game:   build\mizhen_app.exe
