cmake_minimum_required(VERSION 3.16)
project(MizhenTuwei VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(MIZHEN_CORE_SOURCES
    src/core/Code.cpp
    src/core/Cell.cpp
    src/core/Piece.cpp
    src/core/Board.cpp
    src/core/ScoreBoard.cpp
    src/core/TurnManager.cpp
    src/core/Player.cpp
    src/core/Game.cpp
)

set(MIZHEN_IO_SOURCES
    src/io/ConfigManager.cpp
    src/io/SaveManager.cpp
    src/io/RecordManager.cpp
    src/io/ReplayLogger.cpp
)

add_library(mizhen_core ${MIZHEN_CORE_SOURCES} ${MIZHEN_IO_SOURCES})
target_include_directories(mizhen_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(mizhen_ai src/ai/AIStrategy.cpp)
target_link_libraries(mizhen_ai PUBLIC mizhen_core)
target_include_directories(mizhen_ai PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(mizhen_view src/view/ConsoleView.cpp)
target_link_libraries(mizhen_view PUBLIC mizhen_core)
target_include_directories(mizhen_view PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(mizhen_app src/main.cpp)
target_link_libraries(mizhen_app PRIVATE mizhen_view mizhen_ai)

add_executable(mizhen_tests tests/test_main.cpp)
target_link_libraries(mizhen_tests PRIVATE mizhen_core mizhen_ai)

if(MSVC)
    foreach(target mizhen_core mizhen_ai mizhen_view mizhen_app mizhen_tests)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
    endforeach()
else()
    foreach(target mizhen_core mizhen_ai mizhen_view mizhen_app mizhen_tests)
        target_compile_options(${target} PRIVATE -Wall -Wextra -pedantic)
    endforeach()
endif()
