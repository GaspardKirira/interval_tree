cmake_minimum_required(VERSION 3.20)
project(interval_tree LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(interval_tree INTERFACE)
add_library(interval_tree::interval_tree ALIAS interval_tree)

target_include_directories(interval_tree INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(interval_tree INTERFACE /W4 /permissive-)
else()
  target_compile_options(interval_tree INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(interval_tree_basic_test tests/test_basic.cpp)
target_link_libraries(interval_tree_basic_test PRIVATE interval_tree::interval_tree)
add_test(NAME interval_tree.basic COMMAND interval_tree_basic_test)
