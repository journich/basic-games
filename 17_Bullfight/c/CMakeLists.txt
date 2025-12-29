# CMakeLists.txt for Bullfight
# From "BASIC Computer Games" by David Ahl

cmake_minimum_required(VERSION 3.16)

set(GAME_NAME "bullfight")

project(${GAME_NAME} C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Path to common library (which links to interpreter)
set(COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../00_Common/c")

# Include common library - this pulls in the interpreter
add_subdirectory(${COMMON_DIR} common_build)

# Build the game executable
add_executable(${GAME_NAME}
    ${GAME_NAME}.c
)

# Link against basic_compat (which includes interpreter)
target_link_libraries(${GAME_NAME} PRIVATE
    basic_compat
)

target_include_directories(${GAME_NAME} PRIVATE
    ${COMMON_DIR}
)

# Optional: Add test target
enable_testing()

add_test(NAME ${GAME_NAME}_runs
    COMMAND ${GAME_NAME}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
