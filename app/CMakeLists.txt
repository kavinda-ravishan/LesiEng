set(APP_TARGET app)

add_executable(${APP_TARGET} Main.cpp Logger.cpp LesiExcept.cpp Window.cpp Keyboard.cpp Mouse.cpp)

# Find the system OpenGL library (opengl32.lib on Windows)
find_package(OpenGL REQUIRED)

# Link both GLFW and OpenGL
target_link_libraries(${APP_TARGET} PRIVATE 
    glfw
    OpenGL::GL
)
