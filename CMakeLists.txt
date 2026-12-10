cmake_minimum_required(VERSION 3.18)
project(InteropRaylibCUDA LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CUDAToolkit REQUIRED)

add_library(InteropRaylibCUDA SHARED
    src/graphics_resource.cpp
    src/texture.cpp
    src/buffer.cpp
    src/log.cpp
)

target_include_directories(InteropRaylibCUDA PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(InteropRaylibCUDA PRIVATE INTEROP_RAYLIB_CUDA_EXPORTS)

# cudaGraphicsGL* live in cudart: the GL symbols themselves come from the
# context raylib creates, so no GL library is linked here
target_link_libraries(InteropRaylibCUDA PUBLIC CUDA::cudart)
