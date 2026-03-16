add_library(verve_scripting STATIC
    src/stub.cpp
)
target_include_directories(verve_scripting PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_scripting PUBLIC
    verve_core
    verve_ecs
    sol2::sol2
)
