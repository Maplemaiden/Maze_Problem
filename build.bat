@echo off
setlocal
set GPP=C:\Qt\Tools\mingw1310_64\bin\g++.exe
if not exist "%GPP%" set GPP=C:\msys64\ucrt64\bin\g++.exe
if not exist "%GPP%" (
    echo 未找到 g++，请安装 MinGW 或 MSYS2 并修改 build.bat 中的路径。
    exit /b 1
)

if not exist build mkdir build

set FLAGS=-std=c++17 -Wall -Wextra -Isrc
set CORE=src/core/Code.cpp src/core/Cell.cpp src/core/Piece.cpp src/core/Board.cpp

"%GPP%" %FLAGS% -o build/mizhen_tests.exe tests/test_main.cpp %CORE%
if errorlevel 1 exit /b 1

"%GPP%" %FLAGS% -o build/mizhen_app.exe src/main.cpp %CORE% src/view/ConsoleView.cpp
if errorlevel 1 exit /b 1

echo.
echo 构建成功。运行 build\mizhen_tests.exe 或 build\mizhen_app.exe
