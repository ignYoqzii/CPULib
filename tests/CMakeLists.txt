set(CPULIB_TEST_SOURCES
        General_Test.cpp
)

include(FetchContent)

# Keep GoogleTest out of the default install and use the same runtime as the
# rest of the project when building with MSVC.
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(CPULib_tests ${CPULIB_TEST_SOURCES})

target_link_libraries(CPULib_tests
        PRIVATE
        CPULib
        GTest::gtest_main
)

include(GoogleTest)
gtest_add_tests(
        TARGET CPULib_tests
        TEST_LIST CPULIB_TEST_CASES
)

if(CPULIB_TEST_CASES)
    set_tests_properties(
            ${CPULIB_TEST_CASES}
            PROPERTIES
            TIMEOUT 10
    )
endif()

# CTest does not inherit CLion's MinGW runtime path when launched directly.
if(WIN32 AND MINGW AND CPULIB_TEST_CASES)
    get_filename_component(
            CPULIB_MINGW_RUNTIME_DIRECTORY
            "${CMAKE_CXX_COMPILER}"
            DIRECTORY
    )

    set_property(
            TEST
            ${CPULIB_TEST_CASES}
            APPEND
            PROPERTY
            ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:${CPULIB_MINGW_RUNTIME_DIRECTORY}"
    )
endif()
