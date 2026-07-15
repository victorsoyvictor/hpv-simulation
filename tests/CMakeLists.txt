# GoogleTest: prefer a system install, otherwise fetch it.
find_package(GTest QUIET)

if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.15.2
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

# Path to the data files (.cov, .pro) used by some tests.
set(HPV_DATA_DIR "${CMAKE_SOURCE_DIR}/data")

add_executable(hpv_tests
    test_policies.cpp
    test_distributions.cpp
    test_contabilidad.cpp
    test_bugfixes.cpp
    test_integration.cpp
)
target_link_libraries(hpv_tests PRIVATE hpvcore GTest::gtest GTest::gtest_main)
target_compile_definitions(hpv_tests PRIVATE HPV_DATA_DIR="${HPV_DATA_DIR}")
# Ported legacy headers are noisy under -Wall; keep the test build quiet.
target_compile_options(hpv_tests PRIVATE -w)

include(GoogleTest)
gtest_discover_tests(hpv_tests)
