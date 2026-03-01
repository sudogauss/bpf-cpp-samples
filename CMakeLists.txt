cmake_minimum_required(VERSION 3.23)

project(Samples)

# include helpers and requirements

include(cmake/requirements.cmake)
include(cmake/modules.cmake)
include(cmake/program_utils.cmake)

# set cmake and cpp standard options

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug) # always build with debug by default

# set default toolchain

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    message("Using native toolchain")
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/toolchains/native.cmake")
else()
    message("Using the following toolchain: ${CMAKE_TOOLCHAIN_FILE}")
endif()

# check required binaries have been provided

FIND_PROGRAM_REQUIRED("objcopy")
FIND_PROGRAM_REQUIRED("strip")

# include compiler options

include(cmake/compiler_options.cmake)

# add provide modules

if(NOT DEFINED BUILD_MODULES)
    message(FATAL_ERROR "No modules to build have been provided")
endif()

ADD_SELECTED_MODULES(${BUILD_MODULES})