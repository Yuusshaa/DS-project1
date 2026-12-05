#include "GameApp.h"

#include "raylib.h"

#include <cstdio>
#include <exception>
#include <stdexcept>

int main(int argc, char** argv) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 800, "Vault Heist: The Escape Network");
    if (!IsWindowReady()) {
        std::fprintf(stderr, "Unable to initialize the Raylib window.\n");
        return 1;
    }
    SetWindowMinSize(960, 600);
    SetTargetFPS(60);

    int result = 0;
    try {
        GameApp app;
        if (!app.initialize()) {
            throw std::runtime_error("Unable to create the game render canvas.");
        }
        result = app.run(argc, argv);
    } catch (const std::exception& error) {
        std::fprintf(stderr, "Vault Heist error: %s\n", error.what());
        result = 1;
    }
    CloseWindow();
    return result;
}
