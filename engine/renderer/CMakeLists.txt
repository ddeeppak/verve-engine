find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_library(verve_renderer STATIC
    src/gl_loader.cpp
    src/shader.cpp
    src/renderer.cpp
)
target_include_directories(verve_renderer PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_renderer PUBLIC
    verve_core
    glfw
    OpenGL::GL
)
