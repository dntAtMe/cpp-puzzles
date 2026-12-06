cmake_minimum_required(VERSION 3.20)
project(cpp_puzzles LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

enable_testing()

add_library(puzzle_common INTERFACE)
target_include_directories(puzzle_common INTERFACE ${CMAKE_SOURCE_DIR}/include)
if(MSVC)
  target_compile_options(puzzle_common INTERFACE /W4 /permissive- /utf-8 /EHsc)
else()
  target_compile_options(puzzle_common INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Every leetcode/*.cpp is its own executable that self-checks via check()/check_eq().
file(GLOB LC_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/leetcode/*.cpp)
foreach(src ${LC_SOURCES})
  get_filename_component(name ${src} NAME_WE)
  set(target lc_${name})
  add_executable(${target} ${src})
  target_link_libraries(${target} PRIVATE puzzle_common)
  add_test(NAME ${target} COMMAND ${target})
endforeach()

# Every aoc/<year>/dayNN.cpp is its own executable. Tests run only the embedded
# examples, so CI never needs the (uncommitted) personal puzzle inputs.
file(GLOB AOC_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/aoc/*/day*.cpp)
foreach(src ${AOC_SOURCES})
  get_filename_component(name ${src} NAME_WE)
  get_filename_component(dir ${src} DIRECTORY)
  get_filename_component(year ${dir} NAME)
  set(target aoc_${year}_${name})
  add_executable(${target} ${src})
  target_link_libraries(${target} PRIVATE puzzle_common)
  target_compile_definitions(${target} PRIVATE AOC_INPUT="${dir}/inputs/${name}.txt")
  add_test(NAME ${target} COMMAND ${target} --example)
endforeach()
