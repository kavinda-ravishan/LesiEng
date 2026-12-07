set(LESI_APP_TARGET app)

add_executable(${LESI_APP_TARGET} Main.cpp)

target_link_libraries(${LESI_APP_TARGET} PRIVATE ${LESI_ENG_LIB_TARGET})
