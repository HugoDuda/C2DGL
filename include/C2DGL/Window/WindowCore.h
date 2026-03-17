////////////////////////////////////////////////////////////////////////////////
/// @file WindowCore.h
///
/// @brief Core window
///
/// @author Hugo Duda
///
/// @date 2025-12-04
///
/// @copyright MIT License
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_WINDOW_CORE_H
    #define C2DGL_WINDOW_CORE_H
    #define C2DGL_WINDOW_MIN_WIDTH  64
    #define C2DGL_WINDOW_MIN_HEIGHT 64

    typedef enum : uint32_t
    {
        C2DGL_FULLSCREEN = 1 << 0, //< Window fullscreen for primary monitor
    } C2DGL_WINDOW_FLAG;

#endif /* C2DGL_WINDOW_CORE_H */
