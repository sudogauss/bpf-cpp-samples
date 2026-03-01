# Executable

set(MODULE_NAME bpf-basic-sample)

add_executable(${MODULE_NAME})
target_sources(
    ${MODULE_NAME} 
    PUBLIC
    FILE_SET headers
    TYPE HEADERS
    FILES ${CMAKE_SOURCE_DIR}/src/basic.hpp
    PUBLIC
    ${CMAKE_SOURCE_DIR}/src/basic.cpp ${CMAKE_SOURCE_DIR}/src/main.cpp
    )

string(REPLACE ".cmake" "" TOOLCHAIN_NAME_STRIPPED ${CMAKE_TOOLCHAIN_FILE})

set_target_properties(
    ${MODULE_NAME} 
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/runtime/${MODULE_NAME}/${TOOLCHAIN_NAME_STRIPPED}
    )

set(FULL_TARGET_PATH "${CMAKE_BINARY_DIR}/${MODULE_NAME}/${TOOLCHAIN_NAME_STRIPPED}")
set(FULL_STRIPPED_TARGET_PATH "${FULL_TARGET_PATH}.stripped")
set(FULL_DEBUG_SYMBOLS_PATH "${FULL_TARGET_PATH}.debug")

message("${FULL_TARGET_PATH} debug symbols will be extracted to the ${FULL_DEBUG_SYMBOLS_PATH}")

add_custom_command(
    TARGET ${MODULE_NAME} POST_BUILD
    COMMAND objcopy --only-keep-debug 
    "${FULL_TARGET_PATH}" 
    "${FULL_DEBUG_SYMBOLS_PATH}"
    )

message("${FULL_TARGET_PATH} will be stripped from debug symbols to the ${FULL_STRIPPED_TARGET_PATH}")

add_custom_command(
    TARGET ${MODULE_NAME} POST_BUILD
    COMMAND strip --strip-debug 
    "${FULL_TARGET_PATH}" 
    -o "${FULL_STRIPPED_TARGET_PATH}"
    )