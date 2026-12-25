# =========================================================================== #
# Klog                                                                        #
# =========================================================================== #

set(PROJECT_NAME "Klog")

set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(KlogVersion)

cmake_minimum_required(VERSION 3.20)
message(STATUS "CMake version ${CMAKE_VERSION}")

project(${PROJECT_NAME} VERSION ${KLOG_VERSION_MAJOR}.${KLOG_VERSION_MINOR}.${KLOG_VERSION_PATCH} LANGUAGES C)

include(CTest)
enable_testing()

include(CreateTest)

# =========================================================================== #
# Project config                                                              #
# =========================================================================== #

# The .dll is going to the CMAKE_RUNTIME_OUTPUT_DIRECTORY and we for some reason
# cannot find it when linking our unit test and example executables
# Perhaps the real issue is that we are not setting the dll import correctly
# for the consumers???
if (WIN32) # @todo should be IF MULTI CONFIG GENERATOR
    # We use a generator expression here "$<0:>" so the multi config generators
    # don't auto append Debug or Release or whatever the build type is to the
    # end of the path that we are specifying.
    #### set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin$<0:>")
    #### set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib$<0:>")
    #### set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib$<0:>")
    ##set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>")
    ##set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/lib>")
    ##set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/lib>")

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    foreach(CONFIG_TYPE ${CMAKE_CONFIGURATION_TYPES})
        string(TOUPPER ${CONFIG_TYPE} CONFIG_TYPE_UPPER)
        set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_TYPE_UPPER} "${CMAKE_BINARY_DIR}/bin")
        set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_TYPE_UPPER} "${CMAKE_BINARY_DIR}/lib")
        set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_TYPE_UPPER} "${CMAKE_BINARY_DIR}/lib")
    endforeach()
else ()
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
endif ()
message(STATUS "CMAKE_RUNTIME_OUTPUT_DIRECTORY set to ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "CMAKE_LIBRARY_OUTPUT_DIRECTORY set to ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}")
message(STATUS "CMAKE_ARCHIVE_OUTPUT_DIRECTORY set to ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}")

if (EXISTS "${CMAKE_BINARY_DIR}/compile_commands.json")
    message(STATUS "Creating compile_commands.json link in project root directory")
    file(CREATE_LINK "${CMAKE_BINARY_DIR}/compile_commands.json" "${PROJECT_SOURCE_DIR}/compile_commands.json")
else ()
    message(STATUS "CMake binary directory does not contain compile_commands.json file. This is probably the first time running cmake")
endif ()

# Export all symbols on windows
# @todo Conditionally build shared library (shared by default, allow user to specify static)
if (WIN32)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
    message(STATUS "Windows setting CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS to ON")
endif ()

# =========================================================================== #
# C config and compile options                                                #
# =========================================================================== #

# If the compiler is clang, we need to do some buffoonery to get -std=c99 instead of -std=gnu99
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON) # Need ON for OS specific platform functions
message(STATUS "C Standard: C${CMAKE_C_STANDARD}")

message(STATUS "C Compiler Path: ${CMAKE_C_COMPILER}")
message(STATUS "C Compiler Version: ${CMAKE_C_COMPILER_VERSION}")

set(KLOG_CMAKE_C_DESIRED_WARNING_FLAGS -Wall)
if (NOT CMAKE_C_COMPILER_ID STREQUAL "MSVC")
    list(APPEND KLOG_CMAKE_C_DESIRED_WARNING_FLAGS -Wextra -Werror -Wpedantic)
else ()
    list(APPEND KLOG_CMAKE_C_DESIRED_WARNING_FLAGS -W4)
endif ()

set(KLOG_CMAKE_C_FLAGS ${CMAKE_C_FLAGS} ${KLOG_CMAKE_C_DESIRED_WARNING_FLAGS})

message(STATUS "C flags:")
foreach(COMPILE_FLAG ${CMAKE_C_FLAGS})
    message(STATUS "    ${COMPILE_FLAG}")
endforeach()

message(STATUS "Klog specific C flags:")
foreach(COMPILE_FLAG ${KLOG_CMAKE_C_FLAGS})
    message(STATUS "    ${COMPILE_FLAG}")
endforeach()

# =========================================================================== #
# Preprocessor Directives                                                     #
# =========================================================================== #

list(
    APPEND KLOG_COMPILE_DEFINITIONS
    KLOG_VERSION
    KLOG_VERSION_MAJOR=${KLOG_VERSION_MAJOR}
    KLOG_VERSION_MINOR=${KLOG_VERSION_MINOR}
    KLOG_VERSION_PATCH=${KLOG_VERSION_PATCH}
)

if (KLOG_DEBUG)
    list(APPEND KLOG_COMPILE_DEFINITIONS KLOG_DEBUG)
endif ()

if (KLOG_OFF)
    list(APPEND KLOG_COMPILE_DEFINITIONS KLOG_OFF)
endif ()

message(STATUS "Klog specific compile definitions:")
foreach(COMPILE_DEFINITION ${KLOG_COMPILE_DEFINITIONS})
    message(STATUS "    ${COMPILE_DEFINITION}")
endforeach()

# =========================================================================== #
# Source                                                                      #
# =========================================================================== #

set(KLOG_SOURCE_DIR "${PROJECT_SOURCE_DIR}/src")
set(KLOG_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/include")

add_subdirectory("${KLOG_SOURCE_DIR}/klog")

# =========================================================================== #
# Examples                                                                    #
# =========================================================================== #

add_subdirectory(example)

if (EXISTS "${PROJECT_SOURCE_DIR}/scratch" AND EXISTS "${PROJECT_SOURCE_DIR}/scratch/CMakeLists.txt")
    add_subdirectory("${PROJECT_SOURCE_DIR}/scratch")
endif ()

