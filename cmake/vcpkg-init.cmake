# VCPKG toolchain file
if(NOT CMAKE_TOOLCHAIN_FILE)
    set(toolchain_file_path "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
    if (EXISTS "${toolchain_file_path}")
        message("VCPKG toolchain file found: ${toolchain_file_path}")
           set(CMAKE_TOOLCHAIN_FILE "${toolchain_file_path}")
    else()
        message(WARNING "VCPKG toolchain file not found: ${toolchain_file_path}")
    endif()
    include("${toolchain_file_path}")
endif()

set(VCPKG_VERBOSE true)


# =======================================================================
# VCPKG bootstrap / initialization.
# =======================================================================

# CMAKE_EXECUTABLE_SUFFIX isn't available yet because this runs
# before project(), so detect the executable suffix directly.
if(WIN32)
    set(_vcpkg_exe_suffix ".exe")
else()
    set(_vcpkg_exe_suffix "")
endif()
set(VCPKG_PROGRAM "$ENV{VCPKG_ROOT}/vcpkg${_vcpkg_exe_suffix}") # Pull path from environment variable

if(EXISTS "${VCPKG_PROGRAM}")
    message(NOTICE "Found VCPKG Executable: ${VCPKG_PROGRAM}")
else()
    message(FATAL_ERROR "ERROR: '${VCPKG_PROGRAM}' not found!")
endif()
