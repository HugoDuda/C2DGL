/**
 * @file main.c
 * @brief Testing main
 * @author Hugo Duda
 * @date 2025-11-19
 * @copyright MIT License
 */

#include <C2DGL.h>

int main(void)
{
    C2DGL_TextureId player;
    C2DGL_TextureId player2;

    C2DGL.config->enableDebug();
    C2DGL.config->init();
    if (!C2DGL.window->create(1920, 1080, "NULL", 0)) {
        return EXIT_FAILURE;
    }
    player = C2DGL.render->registerTexture("pikachu.png", 3, 4, C2DGL_TRANSFORM(
        .position = (Vector2){0.f, 0.f},
        .scale    = (Vector2){1.0f, 1.0f},
        .origin   = (Vector2){0.f, 0.f}
    ));
    player2 = C2DGL.render->registerTexture("pikachu.png", 4, 4, C2DGL_TRANSFORM(
        .position = (Vector2){1000.f, 1000.f},
        .scale    = (Vector2){1.0f, 1.0f},
        .origin   = (Vector2){0.f, 0.f}
    ));
    if (player == 0) {
        return EXIT_FAILURE;
    }
    while (C2DGL.window->isOpen()) {
        C2DGL.render->draw();
        C2DGL.window->pollEvent();
    }
    return EXIT_SUCCESS;
}
