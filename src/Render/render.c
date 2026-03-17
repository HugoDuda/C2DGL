////////////////////////////////////////////////////////////////////////////////
///
/// @file render.c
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
#include <linux/limits.h>
#include "../Window/Internal.h"

static GLuint c2dgl_compileShader(GLenum type, const char *src)
{
    GLuint shader = glCreateShader(type);
    GLint ok = 0;
    GLchar log[1024];

    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok == GL_FALSE) {
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        glDeleteShader(shader);
        C2DGL_report(
            C2DGL_True,
            C2DGL_STATUS_ERROR,
            log,
            0
        );
    }
    return shader;
}

static GLuint c2dgl_createShader(const char *vs_src, const char *fs_src)
{
    GLuint vs = c2dgl_compileShader(GL_VERTEX_SHADER, vs_src);
    GLuint fs = c2dgl_compileShader(GL_FRAGMENT_SHADER, fs_src);
    GLuint program = 0;
    GLint ok = 0;
    GLchar log[1024];

    if (vs == 0 || fs == 0) {
        glDeleteShader(vs);
        glDeleteShader(fs);
        return 0;
    }
    program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    glDeleteShader(vs);
    glDeleteShader(fs);
    if (ok == GL_FALSE) {
        glGetProgramInfoLog(program, sizeof(log), NULL, log);
        glDeleteProgram(program);
        C2DGL_report(
            C2DGL_True,
            C2DGL_STATUS_ERROR,
            log,
            0
        );
    }
    return program;
}

static c2dgl_SpriteQuad c2dgl_createSpriteQuad(
    C2DGL_TextureId id,
    C2DGL_TextureTransform transform
)
{
    const float vertices[] = {
        ((-transform.scale.x * texturePool.textures[id]->width) /  c2dgl_getWindowWidth()) + (transform.position.x / c2dgl_getWindowWidth()),
        ((-transform.scale.y * texturePool.textures[id]->height) / c2dgl_getWindowHeight()) + (transform.position.y / c2dgl_getWindowHeight()),
        0.f,
        0.f,
        ((transform.scale.x * texturePool.textures[id]->width) / c2dgl_getWindowWidth()) + (transform.position.x / c2dgl_getWindowWidth()),
        ((-transform.scale.y * texturePool.textures[id]->height) / c2dgl_getWindowHeight()) + (transform.position.y / c2dgl_getWindowHeight()),
        1.f,
        0.f,
        ((transform.scale.x * texturePool.textures[id]->width) / c2dgl_getWindowWidth()) + (transform.position.x / c2dgl_getWindowWidth()),
        ((transform.scale.y * texturePool.textures[id]->height) / c2dgl_getWindowHeight()) + (transform.position.y / c2dgl_getWindowHeight()),
        1.f,
        1.f,
        ((-transform.scale.x * texturePool.textures[id]->width) / c2dgl_getWindowWidth()) + (transform.position.x / c2dgl_getWindowWidth()),
        ((transform.scale.y * texturePool.textures[id]->height) / c2dgl_getWindowHeight()) + (transform.position.y / c2dgl_getWindowHeight()),
        0.f,
        1.f
    };
    const unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };
    c2dgl_SpriteQuad spriteQuad = {};

    glGenVertexArrays(1, &spriteQuad.vao);
    glGenBuffers(1, &spriteQuad.vbo);
    glGenBuffers(1, &spriteQuad.ebo);
    glBindVertexArray(spriteQuad.vao);
    glBindBuffer(GL_ARRAY_BUFFER, spriteQuad.vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, spriteQuad.ebo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    return spriteQuad;
}

static C2DGL_Bool c2dgl_initTexture(C2DGL_TextureId id, C2DGL_TextureTransform transform)
{
    glGenTextures(1, &texturePool.textures[id]->tex);
    glBindTexture(GL_TEXTURE_2D, texturePool.textures[id]->tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        texturePool.textures[id]->width,
        texturePool.textures[id]->height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        texturePool.textures[id]->data
    );
    glGenerateMipmap(GL_TEXTURE_2D);
    texturePool.textures[id]->quad    = c2dgl_createSpriteQuad(id, transform);
    texturePool.textures[id]->program = c2dgl_createShader(
        "#version 330 core\n"
        "layout(location = 0) in vec2 a_pos;\n"
        "layout(location = 1) in vec2 a_uv;\n"
        "out vec2 v_uv;\n"
        "void main(void)\n"
        "{\n"
        "    v_uv = a_uv;\n"
        "    gl_Position = vec4(a_pos, 0.0, 1.0);\n"
        "}\n"
        ,
        "#version 330 core\n"
        "in vec2 v_uv;\n"
        "out vec4 frag_color;\n"
        "uniform sampler2D u_tex;\n"
        "void main(void)\n"
        "{\n"
        "    frag_color = texture(u_tex, v_uv);\n"
        "}\n"
    );
    C2DGL_report(
        texturePool.textures[id]->program == 0,
        C2DGL_STATUS_ERROR,
        "Failed to compile shaders",
        C2DGL_False
    );
    return C2DGL_True;
}

#if defined(__GNUC__)
    __attribute__((access(read_only, 1, 2), warn_unused_result))
#endif
static inline C2DGL_Bool c2dgl_isPathValid(
    const char filepath[const C2DGL_NonNull],
    C2DGL_Bool isValid
)
{
    char err[PATH_MAX];

    if (filepath != NULL && strlen(filepath) > (PATH_MAX / 2)) {
        strcpy(err, "Failed to load texture image");
    } else {
        char fullpath[PATH_MAX];
        strcpy(err, "Failed to load texture image:\n    \e[1;97mProvided path:\e[0m \"");
        strcat(err, filepath ? filepath : "NULL pointer");
        // if (filepath != NULL) {
        //     strcat(err, "\"\n    \e[1;97mAbsolute path:\e[0m \"");
        //     realpath(filepath, fullpath);
        //     strcat(err, fullpath);
        // }
        strcat(err, "\"\n    Unable to open file with the path provided, a placeholder is loaded instead");
    }
    C2DGL_report(
        isValid == C2DGL_False,
        C2DGL_STATUS_WARNING,
        err,
        C2DGL_False
    )
    return C2DGL_True;
}

static void c2dgl_sortTexture(void)
{
    c2dgl_texture *tmp = NULL;

    for (size_t i = 2; i <= texturePool.size; ++i) {
        if (texturePool.textures[i]->layer > texturePool.textures[i - 1]->layer) {
            tmp = texturePool.textures[i];
            texturePool.textures[i] = texturePool.textures[i - 1];
            texturePool.textures[i - 1] = tmp;
        }
        if (texturePool.textures[i]->layer == texturePool.textures[i - 1]->layer) {
            if (texturePool.textures[i]->order_in_layer > texturePool.textures[i - 1]->order_in_layer) {
                tmp = texturePool.textures[i];
                texturePool.textures[i] = texturePool.textures[i - 1];
                texturePool.textures[i - 1] = tmp;
            }
        }
    }
}

#if defined(__GNUC__)
    __attribute__((warn_unused_result, access(read_only, 1)))
#endif
C2DGL_TextureId c2dgl_registerTexture(
    const char filepath[const C2DGL_NonNull],
    uint64_t layer,
    uint64_t orderInLayer,
    C2DGL_TextureTransform transform
)
{
    c2dgl_texture *texture = malloc(sizeof *texture);

    assert(texture != NULL && "Allocation failed");
    assert(C2DGL_window.isReady() == C2DGL_True && "Window is not initialized, cannot register texture");
    if (texturePool.textures == NULL) {
        texturePool.capacity = 1;
        texturePool.textures = malloc(sizeof texture * texturePool.capacity);
        assert(texturePool.textures != NULL && "Allocation failed");
    }
    texture->textureId = ++texturePool.size;
    if (texturePool.capacity <= texturePool.size) {
        texturePool.capacity *= 10;
        texturePool.textures = realloc(texturePool.textures, sizeof texture * texturePool.capacity);
        assert(texturePool.textures != NULL && "Allocation failed");
    }
    stbi_set_flip_vertically_on_load(1);
    texture->data = stbi_load(
        filepath,
        &texture->width,
        &texture->height,
        &texture->channels,
        0
    );
    texture->placeholder = !c2dgl_isPathValid(filepath, texture->data ? C2DGL_True : C2DGL_False);
    texture->display = true;
    texturePool.textures[texture->textureId] = texture;
    if (c2dgl_initTexture(texture->textureId, transform) == C2DGL_False) {
        return 0;
    }
    texturePool.textures[texture->textureId]->layer = layer;
    texturePool.textures[texture->textureId]->order_in_layer = orderInLayer;
    c2dgl_sortTexture();
    return texture->textureId;
}

#if defined(__GNUC__)
    __attribute__((cold))
#endif
void c2dgl_hideTexture(C2DGL_TextureId id)
{
    texturePool.textures[id]->display = false;
}

#if defined(__GNUC__)
    __attribute__((cold))
#endif
void c2dgl_displayTexture(C2DGL_TextureId id)
{
    texturePool.textures[id]->display = true;
}

#if defined(__GNUC__)
    __attribute__((hot))
#endif
void c2dgl_drawTexture([[maybe_unused]] C2DGL_TextureId id)
{
    glUseProgram(texturePool.textures[id]->program);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texturePool.textures[id]->tex);
    glUniform1i(glGetUniformLocation(texturePool.textures[id]->program, "u_tex"), 0);
    glBindVertexArray(texturePool.textures[id]->quad.vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
}

void c2dgl_destroyTexture(C2DGL_TextureId id)
{
    if (texturePool.textures[id]->placeholder == C2DGL_False) {
        stbi_image_free(texturePool.textures[id]->data);
    }
}

#if defined(__GNUC__)
    __attribute__((cold))
#endif
void c2dgl_destroyAllTextures(void)
{
    for (C2DGL_TextureId id = 1; id < texturePool.size; ++id) {
        c2dgl_destroyTexture(id);
    }
}

#if defined(__GNUC__)
    __attribute__((hot))
#endif
void c2dgl_draw(void)
{
    C2DGL.window->clear();
    for (C2DGL_TextureId id = 1; id <= texturePool.size; ++id) {
        if (texturePool.textures[id] == NULL) {
            continue;
        }
        c2dgl_drawTexture(id);
    }
    C2DGL.window->swapBuffers();
}

const C2DGL_Render C2DGL_render = {
    c2dgl_registerTexture,
    c2dgl_destroyTexture,
    c2dgl_destroyAllTextures,
    c2dgl_draw,
    c2dgl_hideTexture,
    c2dgl_displayTexture
};
