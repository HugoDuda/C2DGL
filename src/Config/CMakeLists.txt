add_library(C2DGL-config
    ${C2DGL_LIB_TYPE}
    config.c
    ../c2dgl.c
)

find_package(Vulkan REQUIRED)

target_link_libraries(C2DGL-config
    PUBLIC
        c2dgl_glad
        OpenGL::GL
        glfw
        C2DGL-project-warnings
        C2DGL-project-opts
)

target_include_directories(C2DGL-config
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include/C2DGL/
        ${CMAKE_SOURCE_DIR}/src/
        ${CMAKE_SOURCE_DIR}/build/_deps/glfw-src/include/GLFW/
        ${CMAKE_SOURCE_DIR}/build/_deps/volk-src/
        ${CMAKE_SOURCE_DIR}/src/Library/
)

target_compile_options(C2DGL-config
    PRIVATE ${G2DGL_WARN_FLAGS}
)

target_compile_definitions(C2DGL-config
    PUBLIC  C2DGL_BUILD_CONFIG=1
    PRIVATE C2DGL_USE_GLFW=1
    PRIVATE C2DGL_USE_VULKAN=1
    PRIVATE VK_NO_PROTOTYPES
)

if (NOT C2DGL_STATIC_BUILD)
    target_compile_definitions(C2DGL-config
        PUBLIC
        C2DGL_SHARED_BUILD
    )
endif()
