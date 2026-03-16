add_library(verve_core STATIC
    src/stub.cpp
)
target_include_directories(verve_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
