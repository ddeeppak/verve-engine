add_library(verve_audio STATIC
    src/stub.cpp
)
target_include_directories(verve_audio PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_audio PUBLIC
    verve_core
    SDL2::SDL2
)
