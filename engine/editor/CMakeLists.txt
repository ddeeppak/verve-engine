add_library(verve_editor STATIC
    src/stub.cpp
)
target_include_directories(verve_editor PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_editor PUBLIC
    verve_core
    verve_renderer
    verve_ecs
    verve_scene
    imgui::imgui
)
