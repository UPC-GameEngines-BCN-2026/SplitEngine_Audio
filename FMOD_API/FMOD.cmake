set(FMOD_DIR "${CMAKE_CURRENT_LIST_DIR}")

function(add_fmod_library target module name)
    set(inc "${FMOD_DIR}/${module}/inc")
    set(lib "${FMOD_DIR}/${module}/lib/x64")

    if(NOT EXISTS "${lib}/${name}_vc.lib")
        message(FATAL_ERROR "FMOD not found: ${lib}/${name}_vc.lib")
    endif()

    add_library(${target} SHARED IMPORTED GLOBAL)
    set_target_properties(${target} PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${inc}"
        # Release (and default)
        IMPORTED_IMPLIB         "${lib}/${name}_vc.lib"
        IMPORTED_LOCATION       "${lib}/${name}.dll"
        # Debug uses the "L" (logging) builds
        IMPORTED_IMPLIB_DEBUG   "${lib}/${name}L_vc.lib"
        IMPORTED_LOCATION_DEBUG "${lib}/${name}L.dll"
    )
endfunction()

add_fmod_library(FMOD::Core   core   fmod)
add_fmod_library(FMOD::Studio studio fmodstudio)
target_link_libraries(FMOD::Studio INTERFACE FMOD::Core)