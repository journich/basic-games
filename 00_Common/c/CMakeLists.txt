# Common C Library for BASIC Computer Games
#
# Provides BASIC compatibility functions by linking against the
# Altair-C-Basic interpreter library for 100% output compatibility.

cmake_minimum_required(VERSION 3.16)
project(basic_common C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Path to interpreter
set(INTERPRETER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../interpreter")

# Option to use interpreter for full compatibility (recommended)
option(USE_INTERPRETER "Link against Altair-C-Basic interpreter for exact compatibility" ON)

if(USE_INTERPRETER AND EXISTS "${INTERPRETER_DIR}/CMakeLists.txt")
    message(STATUS "Building with Altair-C-Basic interpreter for full compatibility")

    # Build interpreter core library
    add_subdirectory(${INTERPRETER_DIR} interpreter_build EXCLUDE_FROM_ALL)

    # Main compatibility library - uses interpreter
    add_library(basic_compat STATIC
        basic_compat.c
    )

    target_compile_definitions(basic_compat PRIVATE USE_INTERPRETER=1)

    target_include_directories(basic_compat PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${INTERPRETER_DIR}/include
    )

    target_link_libraries(basic_compat PUBLIC
        basic8k_core
        m
    )

    # Also build standalone RND library for reference/testing
    add_library(basic_rnd_standalone STATIC
        basic_rnd.c
    )

    target_include_directories(basic_rnd_standalone PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
    )

    target_link_libraries(basic_rnd_standalone PUBLIC m)

else()
    message(STATUS "Building standalone (interpreter not found)")
    message(WARNING "Standalone mode may not produce 100% compatible output!")

    # Standalone RND library
    add_library(basic_rnd STATIC
        basic_rnd.c
    )

    target_include_directories(basic_rnd PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
    )

    target_link_libraries(basic_rnd PUBLIC m)

    # Compatibility library in standalone mode
    add_library(basic_compat STATIC
        basic_compat.c
        basic_rnd.c
    )

    target_include_directories(basic_compat PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
    )

    target_link_libraries(basic_compat PUBLIC m)

endif()

# Alias for backward compatibility
add_library(basic_common ALIAS basic_compat)
