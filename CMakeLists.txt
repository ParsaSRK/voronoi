cmake_minimum_required(VERSION 3.10)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(voronoi VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SRC 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.ipp"
)

add_executable(${PROJECT_NAME} ${SRC})

target_compile_options(${PROJECT_NAME}
    PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:
        /W4                 # Equivalent to -Wall
        /WX                 # Equivalent to -Werror
        /permissive-        # Equivalent to -pedantic-errors
        /sdl                # Additional security checks (similar to -Weffc++)
    >
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:
        -pedantic-errors    # Disable Compiler Extensions ( So it is compatible with any system )
        -Wall               # Maximum Warning Level
        -Weffc++            # Maximum Warning Level
        -Wextra             # Maximum Warning Level
        -Wsign-conversion   # Maximum Warning Level 
        -Werror             # Warnings as Errors
    >
)
include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(USE_EXTERNAL_GLFW OFF CACHE STRING "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)

FetchContent_MakeAvailable(raylib)

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
