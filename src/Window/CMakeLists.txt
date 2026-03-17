add_library(C2DGL-window
    ${C2DGL_LIB_TYPE}
    window.c
)

message(CMAKE_CURRENT_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(C2DGL-window
    PUBLIC
        c2dgl_glad
        OpenGL::GL
        glfw
        C2DGL-project-warnings
        C2DGL-project-opts
)

target_include_directories(C2DGL-window
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include/C2DGL/
        ${CMAKE_SOURCE_DIR}/build/_deps/glfw-src/include/GLFW/
        ${CMAKE_SOURCE_DIR}/build/_deps/volk-src/
        ${CMAKE_SOURCE_DIR}/src/Library/
)

target_compile_options(C2DGL-window
    PRIVATE ${G2DGL_WARN_FLAGS}
)

target_compile_definitions(C2DGL-window
    PUBLIC  C2DGL_BUILD_WINDOW=1
    PRIVATE C2DGL_USE_GLFW=1
    PRIVATE C2DGL_USE_VULKAN=1
    PRIVATE VK_NO_PROTOTYPES
)

if (NOT C2DGL_STATIC_BUILD)
    target_compile_definitions(C2DGL-window
        PUBLIC
        C2DGL_SHARED_BUILD
    )
endif()
