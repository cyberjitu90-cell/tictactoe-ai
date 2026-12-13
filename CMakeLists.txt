cmake_minimum_required(VERSION 3.16)

project(TicTacToeAI VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tictactoe_game src/game.cpp)
target_include_directories(tictactoe_game PUBLIC include)

add_executable(tictactoe src/main.cpp)
target_link_libraries(tictactoe PRIVATE tictactoe_game)

include(CTest)
if(BUILD_TESTING)
    add_executable(tictactoe_checks tests/test_game.cpp)
    target_link_libraries(tictactoe_checks PRIVATE tictactoe_game)
    add_test(NAME tic_tac_toe_game_checks COMMAND tictactoe_checks)
endif()
