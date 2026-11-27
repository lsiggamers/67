#include "game.hpp"
#include "gameClasses.hpp"
#include "raylib.h"
#include "globalSettings.hpp"
#include "globalFunc.hpp"

// Loads the game textures
void loadGameTextures() {
    levels.push_back(Level("assets/game/level1.png", "assets/game/tileMaps/debugTiles2/debugTexture1.png", "assets/game/levels/level1.json"));
<<<<<<< HEAD
    players.push_back(Player("assets/game/1debug.png", float(windowSize.x / 2), float(windowSize.y / 2)));
=======
    NPCs.push_back(NPC("assets/game/1debug.png", static_cast<float>(windowSize.x / 2), static_cast<float>(windowSize.y / 2)));
>>>>>>> 8c21822 (WIP game)
}

// Unloads the game textures
void unloadGameTextures() {
    levels.clear();     // Clear the levels vector to free up memory
    NPCs.clear(); // Clear the characters vector to free up memory
    players.clear(); // Clear the character to save memory
}