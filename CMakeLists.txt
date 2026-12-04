cmake_minimum_required(VERSION 3.28)
project(raytracer-cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(raytracer src/main.cpp)

target_compile_options(raytracer PRIVATE /W4 /permissive-
  $<$<CONFIG:RelWithDebInfo>:/fsanitize=address>)
target_link_options(raytracer PRIVATE
  $<$<CONFIG:RelWithDebInfo>:/INCREMENTAL:NO>)