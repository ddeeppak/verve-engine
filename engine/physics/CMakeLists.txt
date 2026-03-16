add_library(verve_physics STATIC
    src/stub.cpp
)
target_include_directories(verve_physics PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_physics PUBLIC
    verve_core
)
