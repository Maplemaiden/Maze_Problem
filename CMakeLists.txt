cmake_minimum_required(VERSION 3.16)
project(MizhenTuwei VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 核心库：Code / Cell / Piece / Board
add_library(mizhen_core
    src/core/Code.cpp
    src/core/Cell.cpp
    src/core/Piece.cpp
    src/core/Board.cpp
)
target_include_directories(mizhen_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 界面库
add_library(mizhen_view
    src/view/ConsoleView.cpp
)
target_link_libraries(mizhen_view PUBLIC mizhen_core)
target_include_directories(mizhen_view PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 主程序：随机盘面演示
add_executable(mizhen_app src/main.cpp)
target_link_libraries(mizhen_app PRIVATE mizhen_view)

# 单元测试
add_executable(mizhen_tests tests/test_main.cpp)
target_link_libraries(mizhen_tests PRIVATE mizhen_core)

if(MSVC)
    target_compile_options(mizhen_core PRIVATE /W4 /utf-8)
    target_compile_options(mizhen_view PRIVATE /W4 /utf-8)
    target_compile_options(mizhen_app PRIVATE /W4 /utf-8)
    target_compile_options(mizhen_tests PRIVATE /W4 /utf-8)
else()
    target_compile_options(mizhen_core PRIVATE -Wall -Wextra -pedantic)
    target_compile_options(mizhen_view PRIVATE -Wall -Wextra -pedantic)
    target_compile_options(mizhen_app PRIVATE -Wall -Wextra -pedantic)
    target_compile_options(mizhen_tests PRIVATE -Wall -Wextra -pedantic)
endif()
