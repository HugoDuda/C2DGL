////////////////////////////////////////////////////////////////////////////////
///
/// @file RenderCore.h
///
/// @brief Core render
///
/// @author Hugo Duda
///
/// @date 2025-12-09
///
/// @copyright MIT License
///
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_RENDER_CORE_H
    #define C2DGL_RENDER_CORE_H

    typedef uint64_t C2DGL_TextureId;

    typedef struct
    {
        Vector2 position;
        Vector2 scale;
        Vector2 origin;
    } C2DGL_TextureTransform;

    #define C2DGL_TRANSFORM_DEFAULT ((C2DGL_TextureTransform){ \
        .position = (Vector2){0.f, 0.f},                       \
        .scale    = (Vector2){1.f, 1.f},                       \
        .origin   = (Vector2){0.f, 0.f}                        \
    })

    #define C2DGL_TRANSFORM(...) ((C2DGL_TextureTransform){ __VA_ARGS__ })

#endif /* C2DGL_RENDER_CORE_H */
