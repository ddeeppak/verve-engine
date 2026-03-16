add_library(verve_scene STATIC
    src/stub.cpp
)
target_include_directories(verve_scene PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_scene PUBLIC
    verve_core
    verve_ecs
)
