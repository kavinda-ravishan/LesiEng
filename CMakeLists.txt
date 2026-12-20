cmake_minimum_required (VERSION 3.20)
project(LesiEng VERSION 1.0.0 LANGUAGES C CXX HOMEPAGE_URL "https://github.com/kavinda-ravishan/LesiEng")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(LESI_EXTERNAL_MODULE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external")

if(MSVC)
    add_compile_options(/MP)
endif()

add_subdirectory("${LESI_EXTERNAL_MODULE_DIR}/DirectX-Headers-1.621.0")

# Skip building GLFW's extra targets to speed up compilation
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory("${LESI_EXTERNAL_MODULE_DIR}/glfw-3.5.1")

# Lesi Learn
set(LESI_LEARN_LIB_TARGET lesi_learn)
add_subdirectory(Learning)

# Lesi Lib
set(LESI_ENG_LIB_TARGET lesi_eng)
add_subdirectory(Engine)

# Main App
add_subdirectory(App)
