cmake_minimum_required (VERSION 3.25)

project (ScoreFour CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(myexec src/main.cpp src/board.cpp)
target_include_directories(myexec PRIVATE include)

add_executable(mytest tests/test_l1.cpp src/board.cpp)
target_include_directories(mytest PRIVATE include)

add_executable(cli_game tests/cli_game.cpp src/board.cpp)
target_include_directories(cli_game PRIVATE include)
