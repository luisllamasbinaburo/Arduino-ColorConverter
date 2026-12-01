cmake_minimum_required(VERSION 3.10)
project(ColorConverterTests CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tests tests.cpp ../../src/ColorConverterLib.cpp)
target_include_directories(tests PRIVATE mock ../../src)
if(MSVC)
  target_compile_definitions(tests PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

enable_testing()
add_test(NAME tests COMMAND tests)
