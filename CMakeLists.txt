# SPDX-License-Identifier: MIT
# Copyright (c) 2026 BA7LYA

# --- cmake version ---
cmake_minimum_required(VERSION 3.27)

# --- project ---
project(dsp VERSION 0.1.0 LANGUAGES C CXX)

# --- build options ---
option(${PROJECT_NAME}_BUILD_BENCHMARK "Build benchmarks"    OFF)
option(${PROJECT_NAME}_BUILD_EXAMPLE   "Build examples"      OFF)
option(${PROJECT_NAME}_BUILD_TEST      "Build tests"         OFF)
option(BUILD_SHARED_LIBS               "Build shared libraries" OFF)

# --- includes ---
include(CTest)
include(GNUInstallDirs)

# --- sanitizer ---
set(${PROJECT_NAME}_SANITIZER "" CACHE STRING "Sanitizer to enable: address, thread, undefined")
set_property(CACHE ${PROJECT_NAME}_SANITIZER PROPERTY STRINGS "" address thread undefined)
if(NOT "${${PROJECT_NAME}_SANITIZER}" STREQUAL "")
    if(MSVC)
        if(NOT "${${PROJECT_NAME}_SANITIZER}" STREQUAL "address")
            message(FATAL_ERROR "MSVC supports only ${PROJECT_NAME}_SANITIZER=address")
        endif()
        add_compile_options(/fsanitize=address)
        add_link_options(/fsanitize=address)
        # vcpkg dependencies are built without ASan; keep STL annotations consistent
        # so ASan test/benchmark targets can link against them (avoid LNK2038).
        add_compile_definitions(_DISABLE_STL_ANNOTATION)
    else()
        if("${${PROJECT_NAME}_SANITIZER}" STREQUAL "address")
            set(DSP_SANITIZER_FLAGS -fsanitize=address -fno-omit-frame-pointer)
        elseif("${${PROJECT_NAME}_SANITIZER}" STREQUAL "thread")
            if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
                message(FATAL_ERROR "ThreadSanitizer requires a 64-bit target")
            endif()
            set(DSP_SANITIZER_FLAGS -fsanitize=thread -fno-omit-frame-pointer)
        elseif("${${PROJECT_NAME}_SANITIZER}" STREQUAL "undefined")
            set(DSP_SANITIZER_FLAGS -fsanitize=undefined -fno-omit-frame-pointer)
        else()
            message(FATAL_ERROR "Unsupported ${PROJECT_NAME}_SANITIZER: ${${PROJECT_NAME}_SANITIZER}")
        endif()
        add_compile_options(${DSP_SANITIZER_FLAGS})
        add_link_options(${DSP_SANITIZER_FLAGS})
    endif()
endif()

# --- compiler options ---
add_library(dsp_project_options INTERFACE)
target_compile_features(dsp_project_options INTERFACE cxx_std_23)
if(MSVC)
    target_compile_options(dsp_project_options INTERFACE /W4 /utf-8)
else()
    target_compile_options(dsp_project_options INTERFACE -Wall -Wextra -Wpedantic)
endif()

# --- dependencies (vcpkg manifest) ---
find_package(xxHash CONFIG REQUIRED)

# --- os ---
if(WIN32)
    add_definitions(-DWINVER=0x0A00)       # Windows 10
    add_definitions(-D_WIN32_WINNT=0x0A00) # Windows 10
    add_definitions(-DNOMINMAX)            # disable C2589 min()/max() error
endif()

# --- library ---
add_subdirectory(src)

# --- benchmark ---
if(${PROJECT_NAME}_BUILD_BENCHMARK)
    add_subdirectory(benchmarks)
endif()

# --- examples ---
if(${PROJECT_NAME}_BUILD_EXAMPLE)
    add_subdirectory(examples)
endif()

# --- tests ---
if(${PROJECT_NAME}_BUILD_TEST)
    enable_testing()
    add_subdirectory(tests)
endif()
