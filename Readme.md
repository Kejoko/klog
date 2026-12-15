# Klog

## Building

Note that the top level `CMakeLists.txt` for this project has the `CMAKE_RUNTIME_OUTPUT_DIRECTORY`, `CMAKE_LIBRARY_OUTPUT_DIRECTORY`, and `CMAKE_ARCHIVE_OUTPUT_DIRECTORY` variables set with a generator expression which disables multiple build types within one output directory.
The implication of this is that you'll need to make a distinct build directory for each build type you care about (ex. `.build_debug` and `.build_release`).
If you disagree with this approach, reach out and let me know why.

### Linux

Prerequisites are cmake and ninja, and a c compiler of your choice with the ability to compile c99 source.
You also need valgrind if you wish to run all of the tests.

1. create a build directory
1. cd into your build directory
1. `cmake ..`, optionally with additional flags (listed below)
1. `ninja`

### Windows

I've only ever built klog manually via commandline with cmake on Windows, so I'll only be providing instructions for replication that.
I imagine this will build using Visual Studio solutions, but I dislike working with Visual Studio so I will not be providing instructions on how to do that.
If you get it working with Visual Studio, please feel free to make a PR with instructions, or reach out to me and I can document how to do this!

1. create a build directory
1. cd into your build directory
1. `cmake ..`, optionally with additional flags (listed below)
1. `cmake --build .`

### Additional Flags

- `KLOG_DEBUG` for verbose debugging print information, for debugging Klog itself
- `KLOG_BUILD_TESTS` to build Klog's tests
- `KLOG_BUILD_EXAMPLES` to build Klog's examples

Example: `cmake .. -DCMAKE_BUILD_TYPE=Release -DKLOG_DEBUG=true -DKLOG_BUILD_TESTS=true -DKLOG_BUILD_EXAMPLES=true`

## Contributing

Take a look at the [Contributing.md](./Contributing.md) file.
