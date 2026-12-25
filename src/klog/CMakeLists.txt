# =========================================================================== #
# Klog                                                                        #
# =========================================================================== #

add_library(
    klog SHARED
    ${KLOG_INCLUDE_DIR}/klog/klog.h
    klog.c
    klog_api.h
    klog_state.h
    klog_state.c
    klog_async.h
    klog_async.c
    klog_constants.h
    klog_constants.c
    klog_handle.h
    klog_debug_util.h
    klog_debug_util.c
    klog_platform.h
    klog_platform_posix.c
    klog_platform_windows.c
    klog_initialize.h
    klog_initialize.c
    klog_format.h
    klog_format.c
    klog_output.h
    klog_output.c
)

target_include_directories(klog PUBLIC ${KLOG_INCLUDE_DIR})
target_compile_options(klog PUBLIC ${KLOG_CMAKE_C_FLAGS})
target_compile_definitions(klog PUBLIC ${KLOG_COMPILE_DEFINITIONS})

if (KLOG_BUILD_TESTS)
    create_unit_test_plain(ut/ut-klog_alloc_callback_counts.c klog)
    create_unit_test_plain(ut/ut-klog_async_message_ordering.c klog)
    create_unit_test_plain(ut/ut-klog_deinitialize.c klog)
    create_unit_test_plain(ut/ut-klog_format_input_message.c klog)
    create_unit_test_plain(ut/ut-klog_format_logger_name.c klog)
    create_unit_test_plain(ut/ut-klog_format_prefix.c klog)
    create_unit_test_plain(ut/ut-klog_format_source_location.c klog)
    create_unit_test_plain(ut/ut-klog_format_time.c klog)
    create_unit_test_plain(ut/ut-klog_initialize_parameters_are_valid.c klog)
    create_unit_test_plain(ut/ut-klog_initialize_level_strings_buffer.c klog)
    create_unit_test_plain(ut/ut-klog_logger_create.c klog)
    create_unit_test_plain(ut/ut-klog_logger_level_set.c klog)
    create_unit_test_plain(ut/ut-klog_ring_buffer_usage.c klog)

    create_functional_test(ft/ft-klog_async_1_thread.c klog)
    create_functional_test(ft/ft-klog_async_5_threads.c klog)
    create_functional_test(ft/ft-klog_async_discard.c klog)
    create_functional_test(ft/ft-klog_async_both.c klog)
    create_functional_test(ft/ft-klog_basic.c klog)
    create_functional_test(ft/ft-klog_console.c klog)
    create_functional_test(ft/ft-klog_file.c klog)
    # create_functional_test(ft/ft-klog_stress_st_sync.c klog) # commented out because takes long
    create_functional_test(ft/ft-klog_fail_uninitialized.c klog EXPECT_FAILURE)
    create_functional_test(ft/ft-klog_fail_logger_limit.c klog EXPECT_FAILURE IGNORE_MEMORY)
    create_functional_test(ft/ft-klog_fail_level.c klog EXPECT_FAILURE IGNORE_MEMORY)

    create_profiling_test(pt/pt-klog_sync_vs_async.c klog)
endif ()

# If on windows, we need to symlink the dll to each of our binary executable
# directories, because windows needs the dll in the same dir as the exe.
# This is gross but the only way around this is to modify the system's path
# and that doesn't seem like a good solution.
# This should probably go in the test creation function, such that every
# library which is specified for linking, has its path determined, and then
# the actual library file is copied to the correct location.
if (WIN32)
    add_custom_command(
        TARGET klog
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/klog.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/example
    )
    add_custom_command(
        TARGET klog
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/klog.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/ft
    )
    add_custom_command(
        TARGET klog
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/klog.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/pt
    )
    add_custom_command(
        TARGET klog
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/klog.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/ut
    )
endif ()
