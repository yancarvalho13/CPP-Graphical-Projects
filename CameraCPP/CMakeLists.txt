cmake_minimum_required(VERSION 3.20)
project(CameraCPP)

set(CMAKE_CXX_STANDARD 17)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib)
add_executable(CameraCPP main.cpp)

target_link_libraries(CameraCPP PRIVATE SDL3)
