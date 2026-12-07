file(GLOB_RECURSE LESI_ENG_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Src/*.cpp")

add_library(${LESI_ENG_LIB_TARGET} STATIC 
    ${LESI_ENG_SOURCES}
)

target_include_directories(${LESI_ENG_LIB_TARGET} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/Inc
)

target_include_directories(${LESI_ENG_LIB_TARGET} PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/Src
)

find_package(OpenGL REQUIRED)

target_link_libraries(${LESI_ENG_LIB_TARGET} PRIVATE 
    glfw
    OpenGL::GL
)
