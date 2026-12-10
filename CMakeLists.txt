cmake_minimum_required(VERSION 3.16)
project(seabattle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

add_library(seabattle_core
    src/Ship.cpp
    src/Board.cpp
    src/InputParser.cpp
    src/ConsoleView.cpp
    src/HumanPlayer.cpp
    src/Game.cpp
)
target_include_directories(seabattle_core PUBLIC include)

enable_testing()
add_executable(test_ship tests/test_ship.cpp)
target_link_libraries(test_ship PRIVATE seabattle_core)
add_test(NAME test_ship COMMAND test_ship)

add_executable(test_board tests/test_board.cpp)
target_link_libraries(test_board PRIVATE seabattle_core)
add_test(NAME test_board COMMAND test_board)

add_executable(seabattle src/main.cpp)
target_link_libraries(seabattle PRIVATE seabattle_core)