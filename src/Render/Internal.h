////////////////////////////////////////////////////////////////////////////////
///
/// @file Internal.h
///
/// @brief Interne header for render module
///
/// @author Hugo Duda
///
/// @date 2025-12-09
///
/// @copyright MIT License
///
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_RENDER_INTERNAL_H
    #define C2DGL_RENDER_INTERNAL_H

    #include <glad/gl.h>
    #include <glfw3.h>
    #include <C2DGL.h>
    #define STB_IMAGE_IMPLEMENTATION
    #include "stb_image.h"
    #include "../Window/Internal.h"

    typedef struct GLFWwindow GLFWwindow;

    typedef struct c2dgl_SpriteQuad
    {
        GLuint vao;
        GLuint vbo;
        GLuint ebo;
    } c2dgl_SpriteQuad;

    typedef struct
    {
        c2dgl_SpriteQuad quad;
        C2DGL_TextureId  textureId;
        stbi_uc         *data;
        int              width;
        int              height;
        int              channels;
        C2DGL_Bool       display;
        C2DGL_Bool       placeholder;
        GLuint           tex;
        GLuint           program;
        uint64_t         layer;
        uint64_t         order_in_layer;
    } c2dgl_texture;

    typedef struct
    {
        c2dgl_texture    **textures;
        C2DGL_TextureId  *free_list;
        size_t           size;
        size_t           capacity;
        size_t           free_count;
    } c2dgl_texturePool;

    static c2dgl_texturePool texturePool;

#endif /* C2DGL_RENDER_INTERNAL_H */
