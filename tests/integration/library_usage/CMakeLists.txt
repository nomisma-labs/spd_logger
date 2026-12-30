# SPDX-FileCopyrightText: 2026 Alexey Tkachenko
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 4.4)

include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/kit/std_modules.cmake)
project(spd_logger_library_usage LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(LIBRARY_USAGE_MODE STREQUAL "package")
    find_package(spd_logger CONFIG REQUIRED)
else()
    include(FetchContent)
    FetchContent_Declare(spd_logger SOURCE_DIR ${LIBRARY_USAGE_SOURCE_DIR})
    FetchContent_MakeAvailable(spd_logger)
endif()

enable_testing()

add_executable(use_library use_library_test.cxx)
nom_enable_std_modules(use_library)
target_link_libraries(use_library PRIVATE nom::spd_logger)
add_test(NAME use_library COMMAND use_library)

# This consumer must see the enum and configuration types without the macro header.
add_executable(import_only import_only_test.cxx)
nom_enable_std_modules(import_only)
target_link_libraries(import_only PRIVATE nom::spd_logger)
add_test(NAME import_only COMMAND import_only)

add_executable(fatal fatal_test.cxx)
nom_enable_std_modules(fatal)
target_link_libraries(fatal PRIVATE nom::spd_logger)
add_test(NAME fatal COMMAND ${CMAKE_COMMAND} -DFATAL_EXECUTABLE=$<TARGET_FILE:fatal>
    -P ${CMAKE_CURRENT_SOURCE_DIR}/check_fatal.cmake)

# Initialization misuse is an assertion contract; Release must never execute it.
string(TOLOWER "${CMAKE_BUILD_TYPE}" test_build_type)
if(CMAKE_CONFIGURATION_TYPES OR test_build_type STREQUAL "debug")
    add_executable(uninitialized uninitialized_test.cxx)
    nom_enable_std_modules(uninitialized)
    target_link_libraries(uninitialized PRIVATE nom::spd_logger)
    set(assertion_configurations)
    if(CMAKE_CONFIGURATION_TYPES)
        set(assertion_configurations CONFIGURATIONS Debug)
    endif()
    function(add_uninitialized_test operation expected_function)
        add_test(NAME uninitialized_${operation}
            COMMAND ${CMAKE_COMMAND}
                -DCONTRACT_EXECUTABLE=$<TARGET_FILE:uninitialized>
                -DCONTRACT_OPERATION=${operation}
                -DCONTRACT_FUNCTION=${expected_function}
                "-DCONTRACT_DIAGNOSTIC=not initialized"
                -P ${CMAKE_CURRENT_SOURCE_DIR}/check_contract_failure.cmake
            ${assertion_configurations})
    endfunction()

    add_uninitialized_test(global log_prechecked_level)
    add_uninitialized_test(log log_prechecked_level)
    add_uninitialized_test(direct log)
    add_uninitialized_test(direct_formatted log)
    add_uninitialized_test(prechecked log_prechecked_level)
    add_uninitialized_test(prechecked_formatted log_prechecked_level)
    add_uninitialized_test(set set_log_level)
    add_uninitialized_test(flush flush_logger)
endif()
