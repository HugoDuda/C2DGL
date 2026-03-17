////////////////////////////////////////////////////////////////////////////////
///
/// @file config.c
///
/// @brief Brief
///
/// @author Hugo Duda
///
/// @date 2025-12-07
///
/// @copyright MIT License
///
////////////////////////////////////////////////////////////////////////////////

#include "Internal.h"

static C2DGL_Bool c2dgl_initialized = C2DGL_False;
static C2DGL_Bool c2dgl_debug       = C2DGL_False;

#if defined(__GNUC__)
    __attribute__((access(read_only, 2), nonnull(2)))
#endif
static void c2dgl_glfwErrorCallback(int error_code, const char *description)
{
    char buffer[256];

    snprintf(
        buffer,
        sizeof(buffer),
        "GLFW error %d: %s",
        error_code,
        description ? description : "no description"
    );
    c2dgl_report(C2DGL_STATUS_ERROR, buffer);
}

#if defined(__GNUC__)
    __attribute__((pure, warn_unused_result, returns_nonnull, always_inline))
#endif
static inline const char *c2dgl_statusString(C2DGL_Status status)
{
    switch (status) {
        case C2DGL_STATUS_FATAL:
            return "\e[1;31mC2DGL Fatal Error\e[0m";
        case C2DGL_STATUS_ERROR:
            return "\e[1;91mC2DGL Error\e[0m";
        case C2DGL_STATUS_WARNING:
            return "\e[1;35mC2DGL Warning\e[0m";
        case C2DGL_STATUS_LOG:
            return "C2DGL TraceLog";
        case C2DGL_STATUS_OK: default:
            return "C2DGL Ok";
    }
}

inline void c2dgl_report(C2DGL_Status status, const char message[const restrict C2DGL_NonNull])
{
    if (c2dgl_debug && status != C2DGL_STATUS_OK) {
        fprintf(
            stderr,
            "%s: %s\n",
            c2dgl_statusString(status),
            message
        );
    }
}

#if defined(__GNUC__)
    __attribute__((hot, warn_unused_result, const))
#endif
C2DGL_Bool c2dgl_getDebug()
{
    return c2dgl_debug;
}

void c2dgl_enableDebug()
{
    c2dgl_debug = C2DGL_True;
}

void c2dgl_destroy()
{
    if (c2dgl_initialized == C2DGL_False) {
        return;
    }
    C2DGL.render->destroyAllTextures();
    glfwMakeContextCurrent(NULL);
    C2DGL.window->destroy();
    glfwTerminate();
    c2dgl_initialized = C2DGL_False;
    c2dgl_report(C2DGL_STATUS_LOG, "C2DGL destroyed");
}

void c2dgl_init()
{
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
    c2dgl_initialized = glfwInit() == GLFW_TRUE;
    assert(c2dgl_initialized && "Failed to initialize GLFW");
    glfwSetErrorCallback(c2dgl_glfwErrorCallback);
    atexit(c2dgl_destroy);
    c2dgl_report(C2DGL_STATUS_LOG, "C2DGL initialized");
}

const C2DGL_Config C2DGL_config = {
    c2dgl_init,
    c2dgl_destroy,
    c2dgl_enableDebug,
    c2dgl_getDebug,
};
