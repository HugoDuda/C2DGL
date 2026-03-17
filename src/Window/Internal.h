////////////////////////////////////////////////////////////////////////////////
/// @file Internal.h
///
/// @brief Brief
///
/// @author Hugo Duda
///
/// @date 2026-01-30
///
/// @copyright MIT License
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_WINDOW_INTERNAL_H
    #define C2DGL_WINDOW_INTERNAL_H

    #include <glad/gl.h>
    #include <glfw3.h>
    #include <Window.h>

typedef struct c2dgl_WindowContext
{
    GLFWwindow *context;
    uint16_t    width;
    uint16_t    height;
    const char *title;
    uint32_t    flag;
    float       clearColor[4];
    C2DGL_Bool  ready;
    C2DGL_Bool  open;
} c2dgl_WindowContext;

uint16_t c2dgl_getWindowHeight(void);
uint16_t c2dgl_getWindowWidth(void);

static c2dgl_WindowContext c2dgl_windowContext;

#endif /* C2DGL_WINDOW_INTERNAL_H */
