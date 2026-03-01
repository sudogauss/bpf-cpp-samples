# Looks for the prog and prints fatal error if prog is not found
macro(FIND_PROGRAM_REQUIRED prog)
    find_program(SPROG ${prog})
    if (SPROG STREQUAL "SPROG-NOTFOUND")
        message(FATAL_ERROR "${prog} binary is missing")
    else()
        message("${prog} is found: ${SPROG}")
    endif()
endmacro()