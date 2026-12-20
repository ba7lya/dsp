# SPDX-License-Identifier: MIT
# Copyright (c) 2026 BA7LYA

find_package(benchmark CONFIG REQUIRED)

file(GLOB sources "benchmark_*.cxx")
foreach(source ${sources})
    get_filename_component(name ${source} NAME_WE)
    add_executable(${name} ${source})
    target_link_libraries(
        ${name}
        dsp_project_options
        ba7lya::dsp
        benchmark::benchmark
        xxHash::xxhash
    )
endforeach()
