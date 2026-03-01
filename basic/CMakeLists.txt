cmake_minimum_required(VERSION 3.23)

project(BasicApplication)

# set cmake cpp related options

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug) # always build with debug by default

# Check that required parameters have been provided

if (NOT DEFINED OUTPUT_PATH)
    message(FATAL_ERROR "OUTPUT_PATH need to be provided to cmake...")
endif()

# Check compiler support

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message("GNU compiler is used. Proceeding...")
else()
    message(FATAL_ERROR "${CMAKE_CXX_COMPILER} is not supported...")
endif()

# Check required binaries have been provided

find_program(OBJCOPY_PROG objcopy)
find_program(STRIP_PROG strip)

if (OBJCOPY_PROG STREQUAL "OBJCOPY_PROG-NOTFOUND")
    message(FATAL_ERROR "objcopy binary is missing")
else()
    message("objcopy is found: ${OBJCOPY_PROG}")
endif()

if (STRIP_PROG STREQUAL "STRIP_PROG-NOTFOUND")
    message(FATAL_ERROR "strip binary is missing")
else()
    message("strip is found: ${STRIP_PROG}")
endif()

# Compile options

add_compile_options(-Wall -Wextra -Wpedantic)

if (DEFINED BUILD_32)
    add_compile_options(-m32)
endif()

# Executable

add_executable(${PROJECT_NAME})
target_sources(
    ${PROJECT_NAME} 
    PUBLIC
    FILE_SET headers
    TYPE HEADERS
    FILES ${CMAKE_SOURCE_DIR}/src/basic.hpp
    PUBLIC
    ${CMAKE_SOURCE_DIR}/src/basic.cpp ${CMAKE_SOURCE_DIR}/src/main.cpp
    )

set_target_properties(
    ${PROJECT_NAME} 
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${OUTPUT_PATH}
    )

set(FULL_TARGET_PATH "${CMAKE_BINARY_DIR}/${OUTPUT_PATH}/${PROJECT_NAME}")
set(FULL_STRIPPED_TARGET_PATH "${FULL_TARGET_PATH}.stripped")
set(FULL_DEBUG_SYMBOLS_PATH "${FULL_TARGET_PATH}.debug")

message("${FULL_TARGET_PATH} debug symbols will be extracted to the ${FULL_DEBUG_SYMBOLS_PATH}")

add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND objcopy --only-keep-debug 
    "${FULL_TARGET_PATH}" 
    "${FULL_DEBUG_SYMBOLS_PATH}"
    )

message("${FULL_TARGET_PATH} will be stripped from debug symbols to the ${FULL_STRIPPED_TARGET_PATH}")

add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND strip --strip-debug 
    "${FULL_TARGET_PATH}" 
    -o "${FULL_STRIPPED_TARGET_PATH}"
    )