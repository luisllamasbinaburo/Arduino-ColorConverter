cmake_minimum_required(VERSION 3.10)
project(ColorConverterImages CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The library is compiled as-is against the small Arduino mock used by the tests
add_executable(generator main.cpp ../../src/ColorConverterLib.cpp)
target_include_directories(generator PRIVATE ../../src ../../extras/test/mock)
if(MSVC)
  target_compile_definitions(generator PRIVATE _CRT_SECURE_NO_WARNINGS)
  target_compile_options(generator PRIVATE /utf-8)
endif()
