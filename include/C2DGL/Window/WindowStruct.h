////////////////////////////////////////////////////////////////////////////////
///
/// @file WindowStruct.h
///
/// @brief Public window API structure for C2DGL.
///
/// This header defines the C2DGL_Window interface, which groups all window-
/// related operations (creation, update, drawing and event polling) into a
/// single object-like struct of function pointers.
///
/// @author Hugo Duda
///
/// @date 2025-12-04
///
/// @copyright MIT License
///
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_WINDOW_STRUCT_H
    #define C2DGL_WINDOW_STRUCT_H

/**
 * @struct C2DGL_Window
 * @brief Object-like interface for window management in C2DGL.
 *
 * An instance of this struct (typically ::C2DGL.window) exposes the window
 * operations as function pointers. The underlying implementation is provided
 * by the Window module and uses GLFW/OpenGL internally.
 *
 * Typical usage:
 * @code
 *     C2DGL.config.init();
 *     C2DGL.window.init(1920, 1080, "My window", 0);
 *
 *     while (C2DGL.window.isOpen()) {
 *         C2DGL.window.draw();
 *         C2DGL.window.pollEvent();
 *     }
 *
 *     C2DGL.config.destroy();
 * @endcode
 */
typedef struct C2DGL_Window
{
    /**
     * @brief Initialize the OpenGL window and its context.
     *
     * This function creates the underlying GLFW window and makes its OpenGL
     * context current. It also performs any internal setup required by the
     * Window module (viewport, clear color, etc., depending on implementation).
     *
     * @param width  Window width in pixels (must be > 0).
     * @param height Window height in pixels (must be > 0).
     * @param title  Window title string. If NULL, a default title is used.
     * @param flag   Window creation flags (e.g. ::C2DGL_FULLSCREEN).
     */
    C2DGL_Bool (*create)(
        uint16_t        width,
        uint16_t        height,
        const char     *NULLABLE const title,
        uint32_t        flag
    );

    /**
     * @brief Check whether the window should remain open.
     *
     * Internally, this usually wraps a call to glfwWindowShouldClose().
     *
     * @return ::C2DGL_True if the window is still open and the main loop
     * should continue, ::C2DGL_False otherwise.
     */
    C2DGL_Bool (*isOpen)(void);

    /**
     * @brief Render the current frame and present it on screen.
     *
     * This function typically clears the framebuffer, draws all pending
     * content and swaps the front and back buffers.
     */
    void (*clear)(void);

    void (*swapBuffers)(void);

    /**
     * @brief Poll and process pending window events.
     *
     * This function typically wraps calls such as glfwPollEvents() to update
     * input state, window close requests, resize events, etc.
     */
    void (*pollEvent)(void);

    void (*destroy)(void);

    C2DGL_Bool (*isReady)(void);

    C2DGL_Bool (*getWidth)(void);

    C2DGL_Bool (*getHeight)(void);

    C2DGL_Bool (*getFlag)(void);

} C2DGL_Window;

/**
 * @brief Global window configuration namespace instance.
 *
 * Provides access to ::C2DGL_Window methods.
 */
extern const C2DGL_Window C2DGL_window;

#endif /* C2DGL_WINDOW_STRUCT_H */
