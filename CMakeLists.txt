cmake_minimum_required(VERSION 3.20)
project(TreasureIsland VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Generate compile_commands.json (nice for clang-tidy tooling)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(treasure_island
  src/main.cpp
)

target_compile_features(treasure_island PRIVATE cxx_std_20)

# Basic warnings (MSVC vs others)
if (MSVC)
  target_compile_options(treasure_island PRIVATE /W4 /permissive-)
else()
  target_compile_options(treasure_island PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ---- Tests ----
include(CTest)
enable_testing()

add_executable(treasure_island_tests
  tests/test_game.cpp
)

target_compile_features(treasure_island_tests PRIVATE cxx_std_20)

if (MSVC)
  target_compile_options(treasure_island_tests PRIVATE /W4 /permissive-)
else()
  target_compile_options(treasure_island_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(NAME TreasureIslandTests COMMAND treasure_island_tests)