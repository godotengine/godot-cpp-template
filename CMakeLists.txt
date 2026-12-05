# This is the main CMake script which (summed up) configures a CMake build project on how to build our .dll
# The gdextension .dll build can be run from Visual Studio Community, VSCode, CLion, etc as long as you have installed
# the appropriate CMake add-ons to enable IDE/editor integration with CMake, and the project is in the same directory as
# CMakeLists.txt

# This script can also easily handle adding 3rd party libraries to our gdextension project.
# An official explanation on how it's intended to function is here:

# see also https://github.com/vorlac/godot-roguelite/wiki#cmake-configuration

# =======================================================================
# Main cmake project settings area
# =======================================================================

# Using the same minimum as the godot-cpp project
cmake_minimum_required(VERSION 3.17)

# USE_FOLDERS group cmake generated projects into one (CMakePredefinedTargets) folder
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# Silence unused variable warning when specified from toolchain
if(CMAKE_C_COMPILER)
endif()

# Name for our library:
set(LIBNAME "<your_extension_name_here>")

# Target location for the extension .dll
set(GODOT_PROJECT_DIR "game" CACHE STRING "The directory of a Godot project folder")

# Godot Engine Version For API
set(GODOTCPP_API_VERSION "4.7")

# Make sure all the dependencies are satisfied
find_package(Python3 3.4 REQUIRED)
find_program(GIT git REQUIRED)

find_program(SCONS_PROGRAM NAMES scons)
if (NOT EXISTS "${SCONS_PROGRAM}")
    message(FATAL_ERROR
      "scons not found, it is required for the godot engine build. "
      "Please install scons and confirm it is in your system PATH."
    )
endif()

# Assign CMAKE_MODULE_PATH which will indicate future include statements where the .cmake files to be included may be located
list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/godot-cpp/cmake/"
)
# Tip: "list" arguments allow you to group multiple variables under a single identifier.

# Now we can specify our own project which will inherit any global cmake properties or variables that have been defined.
project(<your_extension_name_here>
    VERSION 0.0.1
    DESCRIPTION "Godot 4.x+ C++ GDExtension."
    HOMEPAGE_URL "https://github.com/DropgoalVictory/godot-gdextension-template"
    LANGUAGES CXX
)

# =======================================================================
# Configure vcpkg submodule and define library.
#   vcpkg:
#     is a submodule (repository within the main one, defined in
#     .gitmodules) It is a program used by CMake further on in this
#     script to easily add 3rd party libraries to our own main .dll
#     (it can priorize dynamic or static linking for the dependency
#     as well as the C runtime based on what the VCPKG_TARGET_TRIPLET
#     variable is set to. For this project static linkage is configured
#     for the library Windows (but the C runtime is dynamically linked)
#     and Linux & MacOS favor dynamic linkage)
# =======================================================================
include(vcpkg-init)
# Tip: "vcpkg-init" is actually a .cmake script located in the cmake/ directory.
#      Include file names in the cmake/ directory don't require a full path or file extension to be specified thanks to the
#      previous CMAKE_MODULE_PATH list definition

# =======================================================================
# Compiler identification
# =======================================================================

set(compiler_is_clang "$<OR:$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:Clang>>")
set(compiler_is_gnu "$<CXX_COMPILER_ID:GNU>")
set(compiler_is_msvc "$<CXX_COMPILER_ID:MSVC>")
# Tip: The compiler we are using is determined by configs in CMakePresets.json, which in turn are picked by the VS Community option we selected


# =======================================================================
# Configure godot-cpp submodule and define libraries.
#   godot-cpp:
#     Configured as a library that will statically link to this project's gdextension dynamic link library.
# =======================================================================

# =======================================================================
# Godot-cpp bindings submodule update/init
# =======================================================================

# Ensure godot-cpp submodule has been updated
if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/godot-cpp/src")
    message(NOTICE "godot-cpp bindings source not found")
    message(NOTICE "initializing/updating the godot-cpp submodule...")

    # update the c++ bindings submodule to populate it with the necessary source for the library
    execute_process(
        COMMAND git submodule update --init godot-cpp
        WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()

# =======================================================================
# Godot C++ bindings library setup/configuration
# =======================================================================

# godot-cpp defaults GODOTCPP_DISABLE_EXCEPTIONS to ON, which adds -fno-exceptions
# as a PUBLIC compile option that propagates to all consumers. Our extension uses
# spdlog/cpptoml which require C++ exceptions, so we disable that flag here.
# godot-cpp itself does not throw exceptions, so this is safe.
set(GODOTCPP_DISABLE_EXCEPTIONS OFF CACHE BOOL "" FORCE)

add_subdirectory(godot-cpp SYSTEM)

# Add godot-cpp's module path and include the exported functions.
# This is made available for documentation generation
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${godot-cpp_SOURCE_DIR}/cmake")
include(GodotCPPModule)

# The godot-cpp target has some of useful properties attached that can be retrieved like so.
get_target_property(GODOTCPP_SUFFIX godot::cpp GODOTCPP_SUFFIX)
get_target_property(GODOTCPP_PLATFORM godot::cpp GODOTCPP_PLATFORM)

# =======================================================================
# 3rd party library setup/configuration (leverages vcpkg)
# =======================================================================

#find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(Microsoft.GSL REQUIRED)

# Tip: The previous packages are in vcpkg's registry, hence why CMake's find_package method can find them.
#      once found, they are respectively referenced by names (eg. fmt, spdlog, flecs)

# =======================================================================
# Our GDExtension dynamic library (.dll) setup/configuration
# =======================================================================

# Point to our library sources as "gdext_sources":
file(GLOB_RECURSE gdext_sources
     CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/extension/src/*.[hc]"
       "${CMAKE_CURRENT_SOURCE_DIR}/extension/src/*.[hc]pp"
)

# Use gdext_sources in order to build a shared library that will be named whatever
# the PROJECT_NAME variable is set to (which will be the same name you set for the
# GDEXTENSION_LIB_NAME variable at the top of this file):
add_library(${LIBNAME}
    SHARED
      ${gdext_sources}
)

# Native C++ tests (doctest), run inside Godot through the NativeTestRunner class. OFF by default so
# shipping builds carry no test code, runner class or doctest.
option(EXTENSION_NATIVE_TESTS "Build the native C++ tests and the NativeTestRunner class" OFF)
if(EXTENSION_NATIVE_TESTS)
    find_package(doctest CONFIG REQUIRED)
    file(GLOB_RECURSE native_test_sources
         CONFIGURE_DEPENDS
           "${CMAKE_CURRENT_SOURCE_DIR}/extension/tests/*.cpp"
    )
    target_sources(${LIBNAME} PRIVATE ${native_test_sources})
    target_compile_definitions(${LIBNAME} PRIVATE RR_NATIVE_TESTS)
    target_include_directories(${LIBNAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/extension/src")
    target_link_libraries(${LIBNAME} PRIVATE doctest::doctest)
endif()

# Tip1: The "add_library()" command is used to specify a library target for this cmake project to build
#       The SHARED keyword tells CMake to create a shared/dynamic library. The gdext_sources file directories are passed to add_library()
#       command to specify the source files for the library.
# Tip2: The .dll isn't built here yet, it's only being pointed at. The build will occur when running cmake --build in the same
#       directory as this CMakeLists.txt file, or if the build command is run from visual studio.

# Set compiler options for the gdextension library based on the compiler being used:
target_compile_options(${PROJECT_NAME} PRIVATE
    $<${compiler_is_msvc}:
        /EHsc
        /utf-8
        /Zc:preprocessor
    >
    $<$<NOT:${compiler_is_msvc}>:
        -Wno-unused-value
        $<${compiler_is_gnu}:
            -Wno-attributes
            -Wno-attributes=rl::
        >
        $<${compiler_is_clang}:
            -Wno-ignored-attributes
            -Wno-unknown-attributes
        >
        $<$<CONFIG:Debug>:
            -g
            -fno-omit-frame-pointer
            -O0
        >
        $<$<CONFIG:Release>:
            -O3
        >
    >
)

# Fetch a list of the xml files to use for documentation and add to our target
file(GLOB_RECURSE DOC_XML LIST_DIRECTORIES NO CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/extension/doc_classes/*.xml")

# conditionally add doc data to compile output
if(DOC_XML)
    if(GODOTCPP_TARGET MATCHES "editor|template_debug")
        target_doc_sources(${LIBNAME} ${DOC_XML})
    endif()
endif()

# =======================================================================
# Dependency linkage (linking dependencies to our .dll build)
# =======================================================================

# gdextension library dependency linkage
#     godot::cpp: Found by CMake thanks to godot-dev-configuration "add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/extern/godot-cpp)" statement.
#     the subdirectory addition runs godot-cpp's own CMakeLists.txt which declares "add_library(godot::cpp ALIAS ${PROJECT_NAME})"
#     CMake automatically exports all targets that are created in the godot-cpp CMakeLists.txt file. This means that the godot::cpp
#     library is accessible and linkable from here.
#
#     The other libraries are found thanks to their definition earlier in "find_package", which is defined by the vcpkg
#     package manager for each dependency added to the project.
target_link_libraries(${LIBNAME}
    PRIVATE godot-cpp
    PRIVATE spdlog::spdlog_header_only
    PRIVATE Microsoft.GSL::GSL
)

# Require at least C++17 for this target
set_property(TARGET ${LIBNAME} PROPERTY CXX_STANDARD 17)

set_target_properties(${LIBNAME}
    PROPERTIES
    # The generator expression here prevents msvc from adding a Debug or Release subdir.
    RUNTIME_OUTPUT_DIRECTORY "$<1:${PROJECT_SOURCE_DIR}/bin/${GODOTCPP_PLATFORM}>"

    PREFIX ""
    OUTPUT_NAME "${LIBNAME}${GODOTCPP_SUFFIX}"
)

set(GODOT_PROJECT_BINARY_DIR "${PROJECT_SOURCE_DIR}/${GODOT_PROJECT_DIR}/bin/${GODOTCPP_PLATFORM}")

add_custom_command(TARGET ${LIBNAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:${LIBNAME}>" "${GODOT_PROJECT_BINARY_DIR}/$<TARGET_FILE_NAME:${LIBNAME}>"
)
