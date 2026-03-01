# A list of available modules that can be built
set(AVAILABLE_MODULES basic)

macro(ADD_SELECTED_MODULES modules)
    foreach(mod IN LISTS ${modules})
        list(FIND ${modules} ${mod} MOD_FOUND)
        if(${MOD_FOUND} EQUAL -1)
            message(WARNING "Ignoring module ${mod}. Supported modules are ${modules}")
        else()
            message(TRACE "Adding module ${mod}")
            add_subdirectory(${mod})
        endif()
    endforeach()
endmacro()