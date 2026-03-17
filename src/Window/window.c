////////////////////////////////////////////////////////////////////////////////
///
/// @file window.c
///
/// @brief Main file of Window module
///
/// @author Hugo Duda
///
/// @date 2025-12-03
///
/// @copyright MIT License
///
////////////////////////////////////////////////////////////////////////////////

#include "Internal.h"

#if defined(__GNUC__)
    __attribute__((access(none, 1), nonnull(1)))
#endif
static void framebuffer_size_callback(
    [[maybe_unused]] GLFWwindow *window,
    int width,
    int height
)
{
    glViewport(0, 0, width, height);
}

#if defined(__GNUC__)
    __attribute__((access(none, 1), nonnull(1)))
#endif
static void window_close_callback(
    [[maybe_unused]] GLFWwindow *window
)
{
    fprintf(stdout, "C2DGL TraceLog: Window closed\n");
}

#if defined(__GNUC__)
    __attribute__((warn_unused_result, cold))
#endif
static C2DGL_Bool c2dgl_createGLFWWindow(void)
{
    c2dgl_windowContext.context = glfwCreateWindow(
        c2dgl_windowContext.width,
        c2dgl_windowContext.height,
        c2dgl_windowContext.title,
        (c2dgl_windowContext.flag & C2DGL_FULLSCREEN) ? glfwGetPrimaryMonitor() : NULL,
        NULL
    );
    C2DGL_report(
        c2dgl_windowContext.context == NULL,
        C2DGL_STATUS_FATAL,
        "Failed to create window OpenGL context",
        C2DGL_False
    )
    return C2DGL_True;
}

#if defined(__GNUC__)
    __attribute__((warn_unused_result, access(read_only, 3)))
#endif
C2DGL_Bool c2dgl_windowInit(
    uint16_t                   width,
    uint16_t                   height,
    const char *NULLABLE const title,
    uint32_t                   flag
)
{
    C2DGL_report(
        width < C2DGL_WINDOW_MIN_WIDTH,
        C2DGL_STATUS_ERROR,
        "Window width can't be < 64",
        C2DGL_False
    )
    C2DGL_report(
        height < C2DGL_WINDOW_MIN_HEIGHT,
        C2DGL_STATUS_ERROR,
        "Window height can't be < 64",
        C2DGL_False
    )
    C2DGL_report(
        c2dgl_windowContext.ready == C2DGL_True,
        C2DGL_STATUS_ERROR,
        "Window is already initialized",
        C2DGL_False
    )
    c2dgl_windowContext.width  = width;
    c2dgl_windowContext.height = height;
    c2dgl_windowContext.title  = title ? title : "C2DGL Window";
    c2dgl_windowContext.flag   = flag;
    glfwDefaultWindowHints();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    if (c2dgl_createGLFWWindow() == C2DGL_False) {
        C2DGL_config.destroy();
        return C2DGL_False;
    }
    glfwMakeContextCurrent(c2dgl_windowContext.context);
    C2DGL_report(
        gladLoadGL(glfwGetProcAddress) == 0,
        C2DGL_STATUS_FATAL,
        "Failed to load glad",
        C2DGL_False
    )
    glfwSwapInterval(1);
    glfwSetWindowCloseCallback(c2dgl_windowContext.context, window_close_callback);
    glfwSetFramebufferSizeCallback(c2dgl_windowContext.context, framebuffer_size_callback);
    {
        int fbw = 0;
        int fbh = 0;
        glfwGetFramebufferSize(c2dgl_windowContext.context, &fbw, &fbh);
        glViewport(0, 0, fbw, fbh);
    }
    c2dgl_windowContext.clearColor[0] = 0.f;
    c2dgl_windowContext.clearColor[1] = 0.f;
    c2dgl_windowContext.clearColor[2] = 0.f;
    c2dgl_windowContext.clearColor[3] = 1.f;
    c2dgl_windowContext.ready = C2DGL_True;
    c2dgl_windowContext.open  = C2DGL_True;
    c2dgl_report(C2DGL_STATUS_LOG, "Window created");
    return C2DGL_True;
}

#if defined(__GNUC__)
    __attribute__((hot, warn_unused_result))
#endif
C2DGL_Bool c2dgl_window_isOpen(void)
{
    C2DGL_report(
        c2dgl_windowContext.ready == C2DGL_False,
        C2DGL_STATUS_WARNING,
        "Window is not initialized, failed to check if it open",
        C2DGL_False
    )
    c2dgl_windowContext.open = (C2DGL_Bool)!glfwWindowShouldClose(c2dgl_windowContext.context);
    return c2dgl_windowContext.open;
}

#if defined(__GNUC__)
    __attribute__((hot))
#endif
void c2dgl_window_clear(void)
{
    C2DGL_report(
        c2dgl_windowContext.open == C2DGL_False,
        C2DGL_STATUS_WARNING,
        "Window is not open, failed to clear",
    )
    glClearColor(
        c2dgl_windowContext.clearColor[0],
        c2dgl_windowContext.clearColor[1],
        c2dgl_windowContext.clearColor[2],
        c2dgl_windowContext.clearColor[3]
    );
    glClear(GL_COLOR_BUFFER_BIT);
}

#if defined(__GNUC__)
    __attribute__((hot))
#endif
void c2dgl_window_swapBuffers(void)
{
    C2DGL_report(
        c2dgl_windowContext.open == C2DGL_False,
        C2DGL_STATUS_WARNING,
        "Window is not open, failed to swap buffers",
    )
    glfwSwapBuffers(c2dgl_windowContext.context);
}

#if defined(__GNUC__)
    __attribute__((hot))
#endif
void c2dgl_window_pollEvent(void)
{
    C2DGL_report(
        c2dgl_windowContext.open == C2DGL_False,
        C2DGL_STATUS_WARNING,
        "Window is not open, failed to poll event",
    )
    glfwPollEvents();
}

#if defined(__GNUC__)
    __attribute__((cold))
#endif
void c2dgl_destroyWindow(void)
{
    C2DGL_report(
        c2dgl_windowContext.ready == C2DGL_False ||
        c2dgl_windowContext.context == NULL,
        C2DGL_STATUS_WARNING,
        "Window is not initialized, failed to destroy it",
    )
    glfwMakeContextCurrent(NULL);
    glfwDestroyWindow(c2dgl_windowContext.context);
    c2dgl_windowContext.context = NULL;
    c2dgl_windowContext.ready   = C2DGL_False;
    c2dgl_windowContext.open    = C2DGL_False;
    c2dgl_report(C2DGL_STATUS_LOG, "Window destroyed");
}

#if defined(__GNUC__)
    __attribute__((const))
#endif
C2DGL_Bool c2dgl_windowIsReady(void)
{
    return c2dgl_windowContext.ready == C2DGL_True &&
    c2dgl_windowContext.context != NULL;
}

#if defined(__GNUC__)
    __attribute__((const))
#endif
uint16_t c2dgl_getWindowWidth(void)
{
    return c2dgl_windowContext.width;
}

#if defined(__GNUC__)
    __attribute__((const))
#endif
uint16_t c2dgl_getWindowHeight(void)
{
    return c2dgl_windowContext.height;
}

#if defined(__GNUC__)
    __attribute__((const, returns_nonnull))
#endif
const char *c2dgl_getWindowTitle(void)
{
    return c2dgl_windowContext.title;
}

#if defined(__GNUC__)
    __attribute__((const))
#endif
uint32_t c2dgl_getWindowFlag(void)
{
    return c2dgl_windowContext.flag;
}

const C2DGL_Window C2DGL_window = {
    c2dgl_windowInit,
    c2dgl_window_isOpen,
    c2dgl_window_clear,
    c2dgl_window_swapBuffers,
    c2dgl_window_pollEvent,
    c2dgl_destroyWindow,
    c2dgl_windowIsReady,
};
