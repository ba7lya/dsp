# SPDX-License-Identifier: MIT
# Copyright (c) 2026 BA7LYA

cmake_minimum_required(VERSION 3.27)
project(dsp_consumer LANGUAGES CXX)

find_package(dsp CONFIG REQUIRED)

add_executable(dsp_consumer main.cxx)
target_link_libraries(dsp_consumer PRIVATE ba7lya::dsp)
