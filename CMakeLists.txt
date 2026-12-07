cmake_minimum_required (VERSION 3.20)
project(LesiEng VERSION 1.0.0 LANGUAGES C CXX HOMEPAGE_URL "https://github.com/kavinda-ravishan/LesiEng")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Skip building GLFW's extra targets to speed up compilation
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(ThirdPartyLibs\\glfw-3.5.1)

set(LESI_ENG_LIB_TARGET lesi_eng)
add_subdirectory(Engine)

add_subdirectory(App)
