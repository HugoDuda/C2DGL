////////////////////////////////////////////////////////////////////////////////
/// @file RenderStruct.h
///
/// @brief Public render API structure for C2DGL.
///
/// @author Hugo Duda
///
/// @date 2026-01-12
///
/// @copyright MIT License
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_RENDER_H
    #define C2DGL_RENDER_H

typedef struct C2DGL_Render
{
    C2DGL_TextureId (*registerTexture)(
        const char filepath[const C2DGL_NonNull],
        uint64_t layer,
        uint64_t orderInLayer,
        C2DGL_TextureTransform transform
    );
    void (*destroyTexture)(
        C2DGL_TextureId id
    );
    void (*destroyAllTextures)(void);
    void (*draw)(void);
    void (*hideTexture)(
        C2DGL_TextureId id
    );
    void (*displayTexture)(
        C2DGL_TextureId id
    );
} C2DGL_Render;

extern const C2DGL_Render C2DGL_render;

#endif /* C2DGL_RENDER_H */
