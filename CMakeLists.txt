cmake_minimum_required(VERSION 3.21) # C23 support starts here
project(C2DGL LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

###############################################################################
# Options
###############################################################################
option(C2DGL_BUILD_WINDOW  "Build window module" ON)
option(C2DGL_BUILD_RENDER  "Build render module" ON)
option(C2DGL_STATIC_BUILD  "Build C2DGL static"  OFF)
option(C2DGL_FETCH_GLAD    "Download glad into external/glad if missing" ON)

if (C2DGL_STATIC_BUILD)
    set(C2DGL_LIB_TYPE STATIC)
else()
    set(C2DGL_LIB_TYPE SHARED)
endif()

###############################################################################
# Common compile flags
###############################################################################
add_library(C2DGL-project-warnings INTERFACE)

target_compile_options(C2DGL-project-warnings
    INTERFACE
        $<$<COMPILE_LANGUAGE:C>:
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wdouble-promotion
            -Wshadow
            -Wformat=2
            -Wundef
            -Wnull-dereference
            -Wimplicit-fallthrough=5
            -Wswitch-enum
            -Wcast-qual
            -Wstrict-prototypes
            -Wcast-align
            -Wpointer-arith
            -Wstrict-aliasing=2
            -Wpadded
        >
)

add_library(C2DGL-project-opts INTERFACE)

target_compile_options(C2DGL-project-opts
    INTERFACE
        $<$<AND:$<COMPILE_LANGUAGE:C>,$<CONFIG:Release>>:-Ofast>
)

###############################################################################
# Dependencies
###############################################################################
include(FetchContent)

if (C2DGL_BUILD_WINDOW OR C2DGL_BUILD_RENDER)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.4
    )
    FetchContent_MakeAvailable(glfw)
endif()

if (C2DGL_BUILD_RENDER)
    find_package(OpenGL REQUIRED)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)

    if (C2DGL_FETCH_GLAD AND NOT EXISTS "${CMAKE_SOURCE_DIR}/external/glad/cmake/CMakeLists.txt")
        FetchContent_Declare(
            glad
            GIT_REPOSITORY https://github.com/Dav1dde/glad.git
            GIT_TAG        glad2
            SOURCE_DIR     "${CMAKE_SOURCE_DIR}/external/glad"
        )
        FetchContent_Populate(glad)
    endif()

    add_subdirectory("${CMAKE_SOURCE_DIR}/external/glad/cmake" glad_cmake)
    glad_add_library(c2dgl_glad REPRODUCIBLE API gl:core=3.3)
endif()

###############################################################################
# Third-party local libs
###############################################################################
add_library(stb STATIC
    ${CMAKE_SOURCE_DIR}/external/stb/deprecated/stb_image.c
)

target_include_directories(stb
    PUBLIC
        ${CMAKE_SOURCE_DIR}/external/stb
)

target_link_libraries(stb
    PUBLIC
        C2DGL-project-warnings
        C2DGL-project-opts
)

###############################################################################
# Subdirectories
###############################################################################
add_subdirectory(src/Config)

if (C2DGL_BUILD_WINDOW)
    add_subdirectory(src/Window)
endif()

if (C2DGL_BUILD_RENDER)
    add_subdirectory(src/Render)
endif()

###############################################################################
# Test executable
###############################################################################
add_executable(C2DGL-test main.c)

target_include_directories(C2DGL-test
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(C2DGL-test
    PRIVATE
        C2DGL-config
        C2DGL-project-warnings
        C2DGL-project-opts
)

if (C2DGL_BUILD_WINDOW)
    target_link_libraries(C2DGL-test PRIVATE C2DGL-window)
endif()

if (C2DGL_BUILD_RENDER)
    target_link_libraries(C2DGL-test PRIVATE C2DGL-render)
endif()
