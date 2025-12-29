# CMakeLists.txt for Tic-Tac-Toe games

cmake_minimum_required(VERSION 3.16)

project(tictactoe C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Path to common library (which links to interpreter)
set(COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../00_Common/c")

# Include common library - this pulls in the interpreter
add_subdirectory(${COMMON_DIR} common_build)

# Build tictactoe1 executable
add_executable(tictactoe1
    tictactoe1.c
)

target_link_libraries(tictactoe1 PRIVATE
    basic_compat
)

target_include_directories(tictactoe1 PRIVATE
    ${COMMON_DIR}
)

# Build tictactoe2 executable
add_executable(tictactoe2
    tictactoe2.c
)

target_link_libraries(tictactoe2 PRIVATE
    basic_compat
)

target_include_directories(tictactoe2 PRIVATE
    ${COMMON_DIR}
)

# Optional: Add test targets
enable_testing()

add_test(NAME tictactoe1_runs
    COMMAND tictactoe1
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

add_test(NAME tictactoe2_runs
    COMMAND tictactoe2
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
