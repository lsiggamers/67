#include "trigonometry.hpp"
#include "raylib.h"
#include "globalSettings.hpp"

// Loading textures for trigonometry application.
void loadTrigonometryTextures() {

}

// Unloading textures for trigonometry application.
void unloadTrigonometryTextures() {

}

static void input() {
    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_C)) {
        openApplication = 0;
    }
}

// Main trigonometry application function
void runTrigonometryApplication() {
    input();
    ClearBackground(WHITE);
}