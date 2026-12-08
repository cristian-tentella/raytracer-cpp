cmake_minimum_required(VERSION 3.28)
project(raytracer-cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(raytracer src/main.cpp "src/stb_impl.cpp"  "src/vec3.h"  "src/color.h" "src/ray.h")

add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE ${CMAKE_SOURCE_DIR}/third_party)

target_link_libraries(raytracer PRIVATE stb)

target_compile_options(raytracer PRIVATE /W4 /permissive-
  $<$<CONFIG:RelWithDebInfo>:/fsanitize=address>)
target_link_options(raytracer PRIVATE
  $<$<CONFIG:RelWithDebInfo>:/INCREMENTAL:NO>)