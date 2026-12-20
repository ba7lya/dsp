# SPDX-License-Identifier: MIT
# Copyright (c) 2026 BA7LYA

find_package(GTest CONFIG REQUIRED)
find_package(tomlplusplus CONFIG REQUIRED)
include(GoogleTest)

configure_file(test_config.hxx.in test_config.hxx @ONLY)

add_executable(dsp_test_common ut/test_common.cxx)
target_link_libraries(
    dsp_test_common
    PRIVATE
        dsp_project_options
        ba7lya::dsp
        GTest::gtest_main
        xxHash::xxhash
)
target_include_directories(dsp_test_common PRIVATE ../src)

add_executable(dsp_test_features integration/test_features.cxx)
target_link_libraries(
    dsp_test_features
    PRIVATE
        dsp_project_options
        ba7lya::dsp
        GTest::gtest_main
        tomlplusplus::tomlplusplus
)
target_include_directories(dsp_test_features PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

add_executable(dsp_test_config ut/test_config.cxx)
target_link_libraries(
    dsp_test_config
    PRIVATE
        dsp_project_options
        ba7lya::dsp
        GTest::gtest_main
)
target_include_directories(dsp_test_config PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

add_executable(dsp_test_hash ut/test_hash.cxx)
target_link_libraries(
    dsp_test_hash
    PRIVATE
        dsp_project_options
        ba7lya::dsp
        GTest::gtest_main
        xxHash::xxhash
)
target_include_directories(dsp_test_hash PRIVATE ../src)

add_executable(dsp_test_feature_edges ut/test_feature_edges.cxx)
target_link_libraries(
    dsp_test_feature_edges
    PRIVATE
        dsp_project_options
        ba7lya::dsp
        GTest::gtest_main
)

# gtest_discover_tests runs the test executable during the build. On Windows,
# place shared gtest/dsp runtime DLLs next to the executable so discovery and
# CTest runs can load them without an external PATH setup.
function(dsp_copy_runtime_dlls target)
    if(NOT WIN32)
        return()
    endif()
    foreach(dependency IN ITEMS dsp GTest::gtest GTest::gtest_main)
        if(TARGET ${dependency})
            get_target_property(dependency_type ${dependency} TYPE)
            if(dependency_type STREQUAL "SHARED_LIBRARY")
                add_custom_command(
                    TARGET ${target}
                    POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "$<TARGET_FILE:${dependency}>"
                        "$<TARGET_FILE_DIR:${target}>"
                )
            endif()
        endif()
    endforeach()
endfunction()

dsp_copy_runtime_dlls(dsp_test_common)
dsp_copy_runtime_dlls(dsp_test_features)
dsp_copy_runtime_dlls(dsp_test_config)
dsp_copy_runtime_dlls(dsp_test_hash)
dsp_copy_runtime_dlls(dsp_test_feature_edges)

include(CTest)
gtest_discover_tests(dsp_test_common)
gtest_discover_tests(dsp_test_features)
gtest_discover_tests(dsp_test_config)
gtest_discover_tests(dsp_test_hash)
gtest_discover_tests(dsp_test_feature_edges)
