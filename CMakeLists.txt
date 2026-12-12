cmake_minimum_required(VERSION 3.21)

project(CMakeMultiFileSample
    VERSION 1.0.0
    DESCRIPTION "Sample multi-file C++ project for CMake build, test, run, and debug verification"
    LANGUAGES CXX
)

# Export compile_commands.json for IDE IntelliSense and static analysis tools
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Shared compiler settings and warning flags
add_library(project_options INTERFACE)
target_compile_features(project_options INTERFACE cxx_std_17)
set_target_properties(project_options PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(project_options INTERFACE /W4 /EHsc)
else()
    target_compile_options(project_options INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Multi-file core library target
add_library(app_core STATIC
    src/calculator.cpp
    src/formatter.cpp
)
target_include_directories(app_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(app_core PRIVATE project_options)

# Main executable target
add_executable(cmake_sample
    src/main.cpp
)
target_link_libraries(cmake_sample PRIVATE app_core project_options)

# CTest configuration
include(CTest)
           
if(BUILD_TESTING)
    add_executable(test_app
        tests/test_app.cpp
    )
    target_link_libraries(test_app PRIVATE app_core project_options)

    add_test(NAME CalculatorAddSub COMMAND test_app add_sub)
    add_test(NAME CalculatorMulDiv COMMAND test_app mul_div)
    add_test(NAME CalculatorDivByZero COMMAND test_app div_zero)
    add_test(NAME FormatterOutput COMMAND test_app formatter)
endif()
