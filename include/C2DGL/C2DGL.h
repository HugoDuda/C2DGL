////////////////////////////////////////////////////////////////////////////////
///
/// @file C2DGL.h
///
/// @brief All library header
///
/// @author Hugo Duda
///
/// @date 2025-12-04
///
/// @copyright MIT License
///
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_H
    #define C2DGL_H

    typedef struct C2DGL_Main C2DGL_Main;
    extern const C2DGL_Main C2DGL;

    #include <Render.h>
    #include <Window.h>

    typedef struct C2DGL_Main
    {
        const C2DGL_Config *config;
        const C2DGL_Window *window;
        const C2DGL_Render *render;
    } C2DGL_Main;


#endif /* C2DGL_H */
