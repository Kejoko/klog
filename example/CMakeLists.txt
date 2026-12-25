# =========================================================================== #
# Example executables                                                         #
# =========================================================================== #

include(CreateExampleExecutable)

if (KLOG_BUILD_EXAMPLES)
    create_example_executable(async.c)
    create_example_executable(basic_console.c)
    create_example_executable(basic_file.c)
    create_example_executable(c_version.c)
    create_example_executable(console_and_file.c)
    create_example_executable(custom_alloc.c)
    create_example_executable(extra_formatting.c)
    create_example_executable(hello_world.c)
    create_example_executable(klog_version.c)
    create_example_executable(minimal.c)
    create_example_executable(minimal_async.c)
    create_example_executable(newlines.c)
endif ()
