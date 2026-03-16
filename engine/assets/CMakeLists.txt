add_library(verve_assets STATIC
    src/stub.cpp
)
target_include_directories(verve_assets PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(verve_assets PUBLIC
    verve_core
)
