set(LESI_ENG_INC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Inc)
set(LESI_ENG_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Src)

file(GLOB_RECURSE LESI_ENG_SOURCES CONFIGURE_DEPENDS 
    "${LESI_ENG_SRC_DIR}/*.cpp"
)

file(GLOB_RECURSE LESI_ENG_HEADERS CONFIGURE_DEPENDS
    "${LESI_ENG_INC_DIR}/*.h"
    "${LESI_ENG_INC_DIR}/*.hpp"
)

add_library(${LESI_ENG_LIB_TARGET} STATIC 
    ${LESI_ENG_SOURCES}
    ${LESI_ENG_HEADERS}
)

source_group(TREE ${LESI_ENG_SRC_DIR} PREFIX "Source Files"
    FILES ${LESI_ENG_SOURCES})

source_group(TREE ${LESI_ENG_INC_DIR} PREFIX "Header Files"
    FILES ${LESI_ENG_HEADERS})

target_include_directories(${LESI_ENG_LIB_TARGET} 
    PUBLIC ${LESI_ENG_INC_DIR}
    PRIVATE ${LESI_ENG_SRC_DIR}
)

find_package(OpenGL REQUIRED)

target_link_libraries(${LESI_ENG_LIB_TARGET} PRIVATE 
    Microsoft::DirectX-Headers
    dxgi
    dxguid
    d3d12
    glfw
)

if(MSVC)
    target_compile_options(${LESI_ENG_LIB_TARGET} PRIVATE /fp:fast)
else()
    target_compile_options(${LESI_ENG_LIB_TARGET} PRIVATE -ffast-math)
endif()
