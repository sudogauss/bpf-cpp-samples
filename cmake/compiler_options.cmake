add_compile_options(-Wall -Wextra -Wpedantic)

if (DEFINED BUILD_32)
    add_compile_options(-m32)
endif()