# =========================================================================== #
# Create an example executable                                                #
# =========================================================================== #

function(create_example_executable main_file)
    set(example_executable_runtime_output_directory "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/example")
    file(MAKE_DIRECTORY ${example_executable_runtime_output_directory})

    get_filename_component(executable_name ${main_file} NAME_WE)
    add_executable(${executable_name} ${main_file})

    target_compile_definitions(${executable_name} PRIVATE ${KLOG_COMPILE_DEFINITIONS})
    target_compile_options(${executable_name} PRIVATE ${KLOG_CMAKE_C_FLAGS})
    target_include_directories(${executable_name} PRIVATE ${KLOG_INCLUDE_DIR})

    set(link_libraries ${ARGN})

    target_link_libraries(${executable_name} PRIVATE ${link_libraries} klog)

    set_target_properties(${executable_name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${example_executable_runtime_output_directory})
    foreach(CONFIG_TYPE ${CMAKE_CONFIGURATION_TYPES})
        string(TOUPPER ${CONFIG_TYPE} CONFIG_TYPE_UPPER)
        set_target_properties(${executable_name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY_${CONFIG_TYPE_UPPER} ${example_executable_runtime_output_directory})
    endforeach()
endfunction()

