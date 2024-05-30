find_package(PkgConfig)
pkg_check_modules(PC_SuperChic QUIET SuperChic)

find_library(SuperChic_LIBRARY
    NAMES superchic
    PATHS ${PC_SuperChic_LIBRARY_DIRS} ${SUPERCHIC_PATH}
    PATH_SUFFIXES lib64 lib build)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(SuperChic
    FOUND_VAR SuperChic_FOUND
    REQUIRED_VARS SuperChic_LIBRARY)

if(SuperChic_FOUND)
    set(SuperChic_LIBRARIES ${SuperChic_LIBRARY})
    set(SuperChic_DEFINITIONS ${PC_SuperChic_CFLAGS_OTHER})
else()
    message(STATUS "SuperChic path was not found. Did you set the $SUPERCHIC_PATH environment variable?")
endif()

if(SuperChic_FOUND AND NOT TARGET SuperChic::SuperChic)
  add_library(SuperChic::SuperChic UNKNOWN IMPORTED)
  set_target_properties(SuperChic::SuperChic PROPERTIES
    IMPORTED_LOCATION "${SuperChic_LIBRARY}"
    INTERFACE_COMPILE_OPTIONS "${PC_SuperChic_CFLAGS_OTHER}")
endif()

mark_as_advanced(SuperChic_LIBRARY)
