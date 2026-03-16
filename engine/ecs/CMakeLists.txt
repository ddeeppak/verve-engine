add_library(verve_ecs STATIC
    src/stub.cpp
)
target_include_directories(verve_ecs PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_ecs PUBLIC
    verve_core
)
