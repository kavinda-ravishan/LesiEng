cmake_minimum_required (VERSION 3.20)
project(LesiEng)

# Skip building GLFW's extra targets to speed up compilation
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(third_party_libs\\glfw-3.5.1)

add_subdirectory(app)