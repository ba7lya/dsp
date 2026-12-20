# SPDX-License-Identifier: GPL-3.0-or-later

add_executable(dsp_features_example features/features_demo.cxx)
target_link_libraries(
    dsp_features_example
    PRIVATE
        dsp_project_options
        ba7lya::dsp
)
