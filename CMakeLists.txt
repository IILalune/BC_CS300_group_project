# Dragon's Dungeon (CS300 group project)
#
# One CMake configure builds the whole project. This file:
#   1. Sets the C++ standard used throughout the project.
#   2. Downloads GoogleTest (via FetchContent), so nobody has to install it.
#   3. Builds the game code once as a library, shared by the game and the tests.
#   4. Builds the game (cs300project) and the test program (cs300project-tests).
#
# Adding code later needs no changes here: every .cpp under src/Classes/ joins
# the game library, and every test/*Test.cpp joins the test program.
#
# Usage, from this folder:
#   cmake -S . -B build      (first time only)
#   cmake --build build
#   ./build/cs300project          (play; add a number such as 42 to replay a floor)
#   ./build/cs300project-tests    (run every test)

cmake_minimum_required(VERSION 3.16)
project(DragonsDungeon LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.15.2
  GIT_SHALLOW    TRUE
)
# Windows note: keeps GoogleTest's runtime library setting consistent with
# the rest of the project so linking doesn't fail on MSVC.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Game library -- everything under src/Classes/. The list and queue templates
# in "Data Structure" are included by their headers, so they are not listed.
file(GLOB_RECURSE DUNGEON_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/Classes/*.cpp"
)
add_library(dungeon_core STATIC ${DUNGEON_SOURCES})
target_include_directories(dungeon_core PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/Data Structure"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/Classes/Navigation"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/Classes/Items and Skills"
)

# Game -- ./build/cs300project
add_executable(cs300project src/main.cpp)
target_link_libraries(cs300project PRIVATE dungeon_core)

# Tests -- ./build/cs300project-tests, or ctest --test-dir build
file(GLOB DUNGEON_TESTS CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/test/*Test.cpp"
)
add_executable(cs300project-tests ${DUNGEON_TESTS})
target_link_libraries(cs300project-tests PRIVATE dungeon_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(cs300project-tests)
