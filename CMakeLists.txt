# Usage, from this folder:
#   cmake -S . -B build      (first time only)
#   cmake --build build
#   ./build/cs300project          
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

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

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
