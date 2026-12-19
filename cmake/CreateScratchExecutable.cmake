# =========================================================================== #
# Functionality for easily creating scratch/sandbox tests                     #
# =========================================================================== #

function(create_scratch_executable main_file)
    set(scratch_executable_runtime_output_directory "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/example")
    file(MAKE_DIRECTORY ${scratch_executable_runtime_output_directory})

    get_filename_component(executable_name ${main_file} NAME_WE)
    add_executable(${executable_name} ${main_file})

    target_compile_definitions(${executable_name} PRIVATE ${KLOG_COMPILE_DEFINITIONS})
    target_compile_options(${executable_name} PRIVATE ${KLOG_CMAKE_C_FLAGS})
    target_include_directories(${executable_name} PRIVATE ${KLOG_INCLUDE_DIR})

    set(link_libraries ${ARGN})

    target_link_libraries(${executable_name} PRIVATE ${link_libraries} klog)
    target_link_libraries(${executable_name} PRIVATE ${link_libraries})

    set_target_properties(${executable_name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/scratch)
    foreach(CONFIG_TYPE ${CMAKE_CONFIGURATION_TYPES})
        string(TOUPPER ${CONFIG_TYPE} CONFIG_TYPE_UPPER)
        set_target_properties(${executable_name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY_${CONFIG_TYPE_UPPER} ${example_executable_runtime_output_directory})
    endforeach()
endfunction()

