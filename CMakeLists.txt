cmake_minimum_required(VERSION 3.15)
project(MathPuzzle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8 /W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_path(BOOST_INCLUDE_DIR boost/random/uniform_int_distribution.hpp
          HINTS ENV BOOST_ROOT)
if(NOT BOOST_INCLUDE_DIR)
    message(FATAL_ERROR "Specify -DBOOST_INCLUDE_DIR=path/to/boost_root")
endif()

add_library(puzzle Edge.cpp Tile.cpp PuzzleTile.cpp Puzzle.cpp)
target_include_directories(puzzle SYSTEM PUBLIC "${BOOST_INCLUDE_DIR}")

add_executable(math_puzzle main.cpp)
target_link_libraries(math_puzzle PRIVATE puzzle)

include(CTest)
if(BUILD_TESTING)
    add_executable(puzzle_tests main.cpp tests.cpp)
    target_compile_definitions(puzzle_tests PRIVATE TEST_PUZZLE)
    target_link_libraries(puzzle_tests PRIVATE puzzle)
    add_test(NAME puzzle_tests COMMAND puzzle_tests)
endif()
