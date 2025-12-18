cmake_minimum_required(VERSION 3.20)

set(CMAKE_CXX_STANDARD 20)

project(occupy_sun)

add_subdirectory(third_party)

add_subdirectory(lib_occupy_sun)

enable_testing()
add_subdirectory(test_ballistics)

add_executable(main main.cpp)

target_link_libraries(main occupy_sun)