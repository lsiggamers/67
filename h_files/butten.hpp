#pragma once
#include "raylib.h"
#include <functional>
#include <string>

class Butten {
    private:
    std::string name; // Name displayed on the butten when rendered.
    std::function<void()> function; // Function called when butten is pressed.
    Rectangle rectangle; // Rectangle, position and size.
    int fontSize; // Size of the font used in the butten.
    Color color; // Color of the rectangle and text inside.
    Color hoverColor; // Color of the inside of the rectangle when mouse is over it.
    float roundness; // Roundness of the rectangle.
    int segments; // Amount of segments in the rounded rectangle when drawn.
    int padding; // Space between the rectangle and the text inside.

    // Recalculates the size of the rectangle to fit text.
    void recalculateSize() {
        rectangle.width = MeasureText(name.c_str(), fontSize) + (padding * 2);
        rectangle.height = fontSize + (padding * 2);
    }
    public:
    // Function called when butten pressed.
    void registerInput() {
        if (CheckCollisionPointRec(GetMousePosition(), rectangle) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            function();
        }
    }

    // Function called every frame do draw butten.
    void draw() {
        if (CheckCollisionPointRec(GetMousePosition(), rectangle)) {
            DrawRectangleRounded(rectangle, roundness, segments, hoverColor);
        }
        DrawRectangleRoundedLines(rectangle, roundness, segments, color);
        DrawText(name.c_str(), rectangle.x + padding, rectangle.y + padding, fontSize, color);
        
    }

    // To change the postion of the rectangle.
    void changePosition(int posX, int posY) {
        rectangle.x = posX;
        rectangle.y = posY;
        recalculateSize();
    }

    // Default construter.
    Butten(int posX, int posY, int fontSize, std::string name, std::function<void()> function, float roundness = 1.0f, int segments = 50, int padding = 5, Color color = BLACK, Color hoverColor = GRAY)
    : fontSize(fontSize), name(name), function(function), roundness(roundness), segments(segments), padding(padding), color(color), hoverColor(hoverColor) {
        rectangle.x = posX;
        rectangle.y = posY;
        recalculateSize();
    }
};