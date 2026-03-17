////////////////////////////////////////////////////////////////////////////////
///
/// @file Window.h
///
/// @brief Public window API for C2DGL.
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

#ifndef C2DGL_WINDOW_H
    #define C2DGL_WINDOW_H

    #include <Config.h>

    #ifndef C2DGL_CONFIG_H
        #error "C2DGL build error: <C2DGL/Config.h> was not included or was included in the wrong order (Need to be included in first)."
    #endif

    #include <Window/WindowStruct.h>
    #include <Window/WindowCore.h>

#endif /* C2DGL_WINDOW_H */
