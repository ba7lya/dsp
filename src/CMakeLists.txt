# SPDX-License-Identifier: MIT
# Copyright (c) 2026 BA7LYA

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

if(NOT PROJECT_VERSION)
    message(FATAL_ERROR "config.hxx generation requires project(dsp VERSION ...)")
endif()

set(DSP_GENERATED_INCLUDE_DIR "${PROJECT_BINARY_DIR}/include")
file(MAKE_DIRECTORY "${DSP_GENERATED_INCLUDE_DIR}")

configure_file(
    "${PROJECT_SOURCE_DIR}/include/config.hxx.in"
    "${DSP_GENERATED_INCLUDE_DIR}/config.hxx"
    @ONLY
)

add_library(dsp)
add_library(ba7lya::dsp ALIAS dsp)
target_compile_features(dsp PUBLIC cxx_std_23)

target_sources(
    dsp
    PUBLIC
        FILE_SET dsp_headers
            TYPE HEADERS
            BASE_DIRS
                "${PROJECT_SOURCE_DIR}/include"
                "${DSP_GENERATED_INCLUDE_DIR}"
            FILES
                "${PROJECT_SOURCE_DIR}/include/common.hxx"
                "${PROJECT_SOURCE_DIR}/include/features.hxx"
                "${DSP_GENERATED_INCLUDE_DIR}/config.hxx"
    PRIVATE
        common.cxx
        features.cxx
)

target_include_directories(
    dsp
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${DSP_GENERATED_INCLUDE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(
    dsp
    PRIVATE
        $<BUILD_INTERFACE:dsp_project_options>
        $<BUILD_INTERFACE:xxHash::xxhash>
)

target_compile_definitions(dsp PRIVATE DSP_BUILDING_LIBRARY)
get_target_property(dsp_type dsp TYPE)
if(dsp_type STREQUAL "STATIC_LIBRARY")
    target_compile_definitions(dsp PUBLIC DSP_STATIC_DEFINE)
endif()

set_target_properties(
    dsp
    PROPERTIES
        CXX_VISIBILITY_PRESET hidden
        POSITION_INDEPENDENT_CODE ON
        VERIFY_INTERFACE_HEADER_SETS ON
)

install(
    TARGETS dsp
    EXPORT dspTargets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    FILE_SET dsp_headers DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/ba7lya/dsp"
)

install(
    EXPORT dspTargets
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/dsp"
    NAMESPACE ba7lya::
)

configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/cmake/dspConfig.cmake.in"
    "${PROJECT_BINARY_DIR}/cmake/dspConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/dsp"
)

write_basic_package_version_file(
    "${PROJECT_BINARY_DIR}/cmake/dspConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMinorVersion
)

install(
    FILES
        "${PROJECT_BINARY_DIR}/cmake/dspConfig.cmake"
        "${PROJECT_BINARY_DIR}/cmake/dspConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/dsp"
)
