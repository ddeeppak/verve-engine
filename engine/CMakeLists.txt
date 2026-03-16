add_subdirectory(core)
add_subdirectory(platform)
add_subdirectory(renderer)
add_subdirectory(physics)
add_subdirectory(audio)
add_subdirectory(ecs)
add_subdirectory(scripting)
add_subdirectory(scene)
add_subdirectory(assets)
add_subdirectory(editor)

# Umbrella target — links all subsystems
add_library(verve_engine INTERFACE)
target_link_libraries(verve_engine INTERFACE
    verve_core
    verve_platform
    verve_renderer
    verve_physics
    verve_audio
    verve_ecs
    verve_scripting
    verve_scene
    verve_assets
    verve_editor
)
