#include "trigonometry.hpp"
#include "raylib.h"
#include "globalSettings.hpp"
/*
class Angle {
private:
    float angle;
public:
    
    float getAngle() {
        return angle;
    }

    void setAngleFloat(float angle) : angle(angle) {}

    void setAngleAngle(Angle newAngle) : angle(newAngle.getAngle()) {}

    Angle(const Angle& newAngle) : angle(newAngle.getAngle()) {}

    Angle(float angle) : angle(angle) {}

    Angle() {}
} A, B, C; // Angles of the triangle
*/
float a, b, c; // Sides of the triangle

// Loading textures for trigonometry application.
void loadTrigonometryTextures() {

}

// Unloading textures for trigonometry application.
void unloadTrigonometryTextures() {

}

// Main input handling function for the trigonometry application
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