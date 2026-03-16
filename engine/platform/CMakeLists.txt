find_package(glfw3 CONFIG REQUIRED)

add_library(verve_platform STATIC
    src/window.cpp
    src/input.cpp
)
target_include_directories(verve_platform PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_platform PUBLIC
    verve_core
    glfw
)
