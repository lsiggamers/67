#include "game.hpp"
#include "gameClasses.hpp"
#include "raylib.h"
#include "globalSettings.hpp"

#include <cstdint>
#include <chrono>
#include <vector>

#define PROGRESSBARLENGHT 300

std::vector<Level> levels;
std::vector<NPC> NPCs;
std::vector<Player> players;
uint8_t currentLevel;

static float collectedCoins = 0;
static float totalCoins = 0;
static bool firstLaunch = true;
static Level* level = nullptr;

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

static void renderProgress() {
    DrawRectangleLines(windowSize.x / 2 - PROGRESSBARLENGHT / 2, 10, PROGRESSBARLENGHT, 30, WHITE);
    if (collectedCoins != 0) {
        DrawRectangle( windowSize.x / 2 - PROGRESSBARLENGHT / 2, 10, collectedCoins / totalCoins * PROGRESSBARLENGHT, 30, WHITE);
    }
}

// Main rendering function for the game application
static void render() {
    ClearBackground(secondaryColor);
    if (level != nullptr) {
        level->render();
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
    renderProgress();
}

// Logic for the game
static void logic() {
    collectedCoins += static_cast<int>(level->levelCoins.collectCheck(players.at(0).characterRectangleReturn()));
}

// Resets the game state variables
static void resetGame() {
    currentLevel = 0;
    if (!levels.empty()) {
        level = &levels.at(static_cast<std::size_t>(currentLevel));
    } else {
        level = nullptr;
    }
    collectedCoins = 0;
    totalCoins = level->totalCoins();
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

    if (!levels.empty()) {
        level = &levels.at(static_cast<std::size_t>(currentLevel));
    } else {
        level = nullptr;
    }

    if (input()) { // If input returns true, exit the game application
        unloadGameTextures();
        firstLaunch = true;
        return;
    }

    logic();
    render();

    if (openApplication == 0) {
        unloadGameTextures();
        firstLaunch = true;
        return;
    }
}