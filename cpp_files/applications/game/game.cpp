#include "game.hpp"
#include "gameClasses.hpp"
#include "raylib.h"
#include "globalSettings.hpp"

#include <cstdint>
#include <chrono>
#include <vector>

std::vector<Level> levels;
std::vector<NPC> NPCs;
std::vector<Player> players;
uint8_t currentLevel;

static bool firstLaunch = true;

// Main input handling function for the game application
static bool input() {
    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_C)) {
        openApplication = 0;
        return true;
    }
    if (!players.empty()) {
        players.at(0).input();
    }
    return false;
}

// Main rendering function for the game application
static void render() {
    auto level = levels.at(int(currentLevel));
    ClearBackground(secondaryColor);
    if (!levels.empty()) {
        level.render();  
    }
    if (!NPCs.empty()) {
        for (int8_t i = 0; i < NPCs.size(); i++) {
            NPCs.at(i).render();
        }
    }
    if (!players.empty()) {
        players.at(0).move();
        players.at(0).render();
    }
#if developerMode
    for (int i = 0; i < level.levelTiles.tileRectangles.size(); i++) {
        gamedraw::DrawRectangleLines(level.levelTiles.tileRectangles.at(i).x, level.levelTiles.tileRectangles.at(i).y, level.levelTiles.tileRectangles.at(i).width, level.levelTiles.tileRectangles.at(i).height, WHITE);
    }
#endif
}

// Resets the game state variables
static void resetGame() {
    currentLevel = 0;
    if (!players.empty()) {
        players.at(0).reset();
    }
}

// Initialize variables, textures and others for the first launch (and relaunches)
static void launchFunc() {
    ClearBackground(primaryColor);
    DrawCenteredText("Loading Textures...", windowSize.x / 2, windowSize.y / 2, 30, secondaryColor);
    loadGameTextures();
    resetGame();
    firstLaunch = false;
}

// Main function to run the game application
void runGameApplication() {
    // If this is the first launch of the game, load the game textures and reset
    if (firstLaunch) {launchFunc(); return;}

    if (input()) { // If input returns true, exit the game application
        unloadGameTextures();
        firstLaunch = true;
        return;
    }
    render();

    if (openApplication == 0) {
        unloadGameTextures();
        firstLaunch = true;
    }
}