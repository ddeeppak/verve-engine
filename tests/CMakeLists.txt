add_executable(verve_tests test_main.cpp)
target_link_libraries(verve_tests PRIVATE
    verve_engine
    Catch2::Catch2WithMain
)

include(CTest)
include(Catch)
catch_discover_tests(verve_tests)
