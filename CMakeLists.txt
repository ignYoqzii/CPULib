cmake_minimum_required(VERSION 3.23)

project(
        CPULib
        VERSION 0.1.0
        LANGUAGES CXX
)

add_library(CPULib STATIC)

target_sources(
        CPULib
        PRIVATE
        Bus/Bus.cpp
        CPU/CPU.cpp
        CPU/CPU_Decoder.cpp
        CPU/CPU_Executor.cpp
        CPU/CPU_Fetcher.cpp
        CPU/Register.cpp
        Exceptions/BusFault.cpp
        Exceptions/CPUFault.cpp
        Memory/RAM.cpp
        Memory/ROM.cpp
        PUBLIC
        FILE_SET HEADERS
        BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}"
        FILES
        Bus/Bus.h
        Bus/BusDevice.h
        CPU/CPU.h
        CPU/Instruction.h
        CPU/Register.h
        Exceptions/BusFault.h
        Exceptions/CPUFault.h
        Memory/RAM.h
        Memory/ROM.h
)

target_include_directories(
        CPULib
        PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_features(CPULib PUBLIC cxx_std_23)

option(
        CPULIB_BUILD_TESTS
        "Build CPULib's tests"
        ${PROJECT_IS_TOP_LEVEL}
)

if(CPULIB_BUILD_TESTS)
    include(CTest)

    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif()
endif()
