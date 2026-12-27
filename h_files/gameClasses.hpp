#pragma once
#include "raylib.h"
#include "globalFunc.hpp"
#include "globalSettings.hpp"

#include <vector>
#include <cstdint>
#include <iostream>
#include <string>
#include <fstream>
#include <cmath>
#include <nlohmann/json.hpp>

#define playerAcceleration 10 // Define the player acceleration in pixels per second squared.
#define GRAVITY 50 // Define the gravity constant for the game, in pixels per second squared.
#define FRICTION 2 // Define the friction constant for the game.
#define AIRRESISTANCE 0.05f // Define the air resistance konstant for the game.

#define TILE_GRID_SIZE_X 20 // Define the size of a tile grid in a level
#define TILE_GRID_SIZE_Y 20 // Define the size of a tile grid in a level

// Coinrelated Definitions

#define COINSIZE 16 // Define the height and width of a coin
#define COINSHEETLENGHT  14 // Define the lenght of a coinSheet

extern uint8_t currentLevel;

// Namespace for drawing functions that adjust positions based on the window size
namespace gamedraw {
    // Converter for RAYLIB function to draw it in a square in the midle of the screen.
    static void DrawTexture(Texture2D texture, int posX, int posY, Color tint) {
        ::DrawTexture(texture, posX + (windowSize.x / 4), posY, tint);
    }

    // Converter for RAYLIB function to draw it in a square in the midle of the screen.
    static void DrawRectangleLines(int posX, int posY, int width, int height, Color color) {
        ::DrawRectangleLines(posX + (windowSize.x / 4), posY, width, height, color);
    }

    // Converter for RAYLIB function to draw a rectangles lines in a square in the midle of the screen. Now passing a rectangle, not it's parameters.
    static void DrawRectangleLines(Rectangle rec, Color color) {
        ::DrawRectangleLines(rec.x + (windowSize.x / 4), rec.y, rec.width, rec.height, color);
    }
}

// The positions and accelerations of a character in the game, used for both NPCs and Players
class ObjectPosition {
public:
    int x_position; // x-position
    int y_position; // y-position

    float x_velocity; // velocity in x
    float y_velocity; // velocity in y

    int x_acceleration; // acceleration in x
    int y_acceleration; // acceleration in y
 
    // Clears the acceleration values
    void clearAcceleration() {
        x_acceleration = 0;
        y_acceleration = 0;
    }

    // Clears the velocity values
    void clearVelocity() {
        x_velocity = 0.0f;
        y_velocity = 0.0f;
    }

    // Clears the position values
    void clearPosition() {
        x_position = 0;
        y_position = 0;
    }

    // Clears all values: acceleration, velocity, and position
    void clearAll() {
        clearAcceleration();
        clearVelocity();
        clearPosition();
    }

    // Default constructor
    ObjectPosition(int x_position = 0, int y_position = 0, float x_velocity = 0, float y_velocity = 0)
    : x_position(x_position), y_position(y_position), x_velocity(x_velocity), y_velocity(y_velocity) {}
};

// Class representing a coin in the game
class Coin {
public:
    Rectangle coinRectangle; // Rectangle used for collision detection
    bool collected = false;

    // Default constructor
    Coin(int posX, int posY) {
        coinRectangle.x = posX;
        coinRectangle.y = posY;
        coinRectangle.width = windowSize.y / TILE_GRID_SIZE_X;
        coinRectangle.height = windowSize.y / TILE_GRID_SIZE_Y;
    }
};

// Class representing a map of coins in a level
class LevelCoins {
private:
    Texture2D coinTextures[COINSHEETLENGHT]; // Texture drawn when the coin is rendered
    std::vector<Coin> coins; // Vector of coins in the level
    uint8_t activeTexture; // Current texture being loaded from coinTextures[]
    const float requiredFlipTime = 0.1f; // Time required for the coin to rotate once
    float flipTime = 0.0f; // Time since last coin rotation (Partly, not full)
public:
    // Returns the total amount of coins in the level
    std::size_t totalCoins() {
        return coins.size();
    }

    // Method to render all coins in the coinMap
    void render() {
        flipTime += GetFrameTime();

        if (flipTime >= requiredFlipTime) {
            activeTexture++;
            if (COINSHEETLENGHT <= activeTexture) {
                activeTexture = 0;
            }
            flipTime = 0.0f;
        }

        for (Coin &coin : coins) {
            if (!coin.collected) {
                gamedraw::DrawTexture(coinTextures[activeTexture], coin.coinRectangle.x, coin.coinRectangle.y, WHITE);
#if developerMode
                gamedraw::DrawRectangleLines(coin.coinRectangle, BLUE);
#endif
            }
        }
    }

    // Checks if the player is in contact with a coin, if so removing it and returning a count of how many collected in the frame.
    int collectCheck(Rectangle playerRec) {
        int collected = 0;
        for (Coin &coin : coins) {
            if (!coin.collected) {
                if (CheckCollisionRecs(playerRec, coin.coinRectangle)) {
                    coin.collected = true;
                    collected++;
                }
            }
        }
        return collected;
    }

    // Default constructor.
    LevelCoins(const char* levelJSON) {
        Image coinSheet = LoadImage("assets/game/coinSheet.png");
        for (int i = 0; i < COINSHEETLENGHT; i++) {
            Rectangle position = {
                i * 16.0f,
                0.0f,
                16.0f,
                16.0f
            };
            Image coinImage = ImageFromImage(coinSheet, position);
            ImageResize(
                &coinImage,
                windowSize.y / TILE_GRID_SIZE_X,
                windowSize.y / TILE_GRID_SIZE_Y
            );
            coinTextures[i] = LoadTextureFromImage(coinImage);
            UnloadImage(coinImage);
        }
        std::string filePath = levelJSON ? levelJSON : "";
        if (filePath.size() >= 5 && filePath.compare(filePath.size() - 5, 5, ".json") == 0) {
            std::ifstream fileStream(levelJSON);
            nlohmann::json jsonData = nlohmann::json::parse(fileStream, nullptr, false);

            for (int x = 0; x < TILE_GRID_SIZE_X; x++) {
                for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                    if (jsonData["coinData"][x][y] == 1) {
                        coins.push_back(Coin(x * (windowSize.y / TILE_GRID_SIZE_X), y * (windowSize.y / TILE_GRID_SIZE_Y)));
                    }
                }
            }

            fileStream.close(); // Close the file stream after reading
            jsonData.clear(); // Clear the JSON data to free up memory
        } else {
            std::cout << "Error: Invalid file format. Expected a JSON file in creation of LevelTiles.\n";
            globalShutoff = true; // Set globalShutoff to true to indicate an error
        }
    }
};

// Class representing a tile map, which contains the textures for the tiles used in a level
class TileMap {
private:
    Texture2D tileTextures[10]; // Index 0 is debug; indices 1-9 are the tile textures
public:
    // Returns it Texture at n's position
    Texture2D at(int n) {
        if (n == 0) {
            std::cout << "returned debug texture by request\n";
            return tileTextures[0];
        } else if (n < 0 || n > 9) {
            std::cout << "ERROR: Out of bounds. The position in the array you are trying to reach is out of bounds. Returning debugTexture\n";
            return tileTextures[0];
        }
        return tileTextures[n];
    }

    // Default constructor to create TileMap, pass the path for the first tile in the folder where the 9 tiles are stored.
    TileMap(const char* path) {
        std::string filePath = path ? path : "";
        if (filePath.size() >= 5 && filePath.compare(filePath.size() - 5, 5, "1.png") == 0) {
            tileTextures[0] = loadTexture("assets/game/1debug.png", windowSize.y / TILE_GRID_SIZE_X, windowSize.y / TILE_GRID_SIZE_Y);
            for (int i = 1; i <= 9; i++) {
                filePath[filePath.size() - 5] = static_cast<char>('0' + i);
                tileTextures[i] = loadTexture(filePath.c_str(), windowSize.y / TILE_GRID_SIZE_X, windowSize.y / TILE_GRID_SIZE_Y);
            }
        } else {
            std::cout << "Error: Invalid file format. Expected a PNG file ending in \"1.png\" in creation of TileMap.\n";
            globalShutoff = true; // Set globalShutoff to true to indicate an error
        }
    }
};

// Class representing the tiles in a level, including their textures and positions
class LevelTiles {
private:
    TileMap tileMap; // Instance of TileMap to manage tile textures
    uint8_t tileData[TILE_GRID_SIZE_X][TILE_GRID_SIZE_Y]; // TILE_GRID_SIZE_X x TILE_GRID_SIZE_Y grid of tiles, each tile represented by a uint8_t

    // Logic only implemented in void tileDataRecalculate()
    void tileDataRecalculationLogic(int x, int y) {
        if (tileData[x][y + 1] != 10) {
            if (tileData[x + 1][y] != 10) {
                if (tileData[x - 1][y] != 10) {
                    if (tileData[x][y - 1] != 10) {
                        tileData[x][y] = 5;
                    } else {
                        tileData[x][y] = 2;
                    }
                } else {
                    if (tileData[x][y - 1] != 10) {
                        tileData[x][y] = 4;
                    } else {
                        tileData[x][y] = 1;
                    }
                }
            } else {
                if (tileData[x - 1][y] != 10) {
                    if (tileData[x][y - 1] != 10) {
                        tileData[x][y] = 6;
                    } else {
                        tileData[x][y] = 3;
                    }
                } else {
                    if (tileData[x][y - 1] != 10) {
                        tileData[x][y] = 5;
                    } else {
                        tileData[x][y] = 2;
                    }
                }
            }
        } else {
            if (tileData[x + 1][y] != 10) {
                if (tileData[x - 1][y] != 10) {
                    if (tileData[x][y - 1] != 10) {
                        tileData[x][y] = 8;
                    } else {
                        tileData[x][y] = 2;
                    }
                } else {
                    if (tileData[x][y - 1] != 10) {
                        tileData[x][y] = 7;
                    } else {
                        tileData[x][y] = 1;
                    }
                }
            } else {
                if (tileData[x - 1][y] != 10) {
                    if (tileData[x][y - 1] != 10) {
                        tileData[x][y] = 9;
                    } else {
                        tileData[x][y] = 3;
                    }
                } else {
                    if (tileData[x][y - 1] != 10) {
                        tileData[x][y] = 8;
                    } else {
                        tileData[x][y] = 2;
                    }
                }
            }
        }
    }
    
    // Recalculates which texture each tile should be
    void tileDataRecalculate() {
        for (int x = 0; x < TILE_GRID_SIZE_X; x++) {
            for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                if (tileData[x][y] != 10) { // If the tile is not blank
                    if (tileData[x][y] < 0 || tileData[x][y] > 9) { // If the tile type is out of bounds
                        std::cout << "Error: Tile type out of bounds in tileDataRecalculate.\n";
                        globalShutoff = true; // Set globalShutoff to true to indicate an error
                        return;
                    }
                    
                    // Logic here
                    tileDataRecalculationLogic(x, y);
                }
            }
        }
    }
public:
    std::vector<Rectangle> tileRectangles; // Vector of rectangles representing the tiles, used for collision detection

    // Method to set a tile at a specific position in the grid
    void setTile(int x, int y, uint8_t tileType) {
        if (x >= 0 && x < TILE_GRID_SIZE_X && y >= 0 && y < TILE_GRID_SIZE_Y) {
            tileData[x][y] = tileType;
        } else {
            std::cout << "Error: Tile coordinates out of bounds in setTile.\n";
        }
        tileDataRecalculate();
    }

    // Method to render the tiles
    void render() {
        for (int x = 0; x < TILE_GRID_SIZE_X; x++) {
            for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                if (tileData[x][y] != 10) { // Render blank tiles
                    gamedraw::DrawTexture(tileMap.at(tileData[x][y]), x * (windowSize.y / TILE_GRID_SIZE_X), y * (windowSize.y / TILE_GRID_SIZE_Y), WHITE);
                }
            }
        }
    }

    // Constructor to load textures and initialize tileData from a file
    LevelTiles(TileMap tileMap, const char* levelJSON) : tileMap(tileMap) {
        std::string filePath = levelJSON ? levelJSON : "";
        if (filePath.size() >= 5 && filePath.compare(filePath.size() - 5, 5, ".json") == 0) {
            // Load tile data from the specified file
            // Implement tile data loading logic here so that a true is set to "4" in tileData and false is set to "10" in tileData for each tile based on the file content
            std::ifstream fileStream(levelJSON);
            nlohmann::json jsonData = nlohmann::json::parse(fileStream, nullptr, false);

            for (int x = 0; x < TILE_GRID_SIZE_X; x++) {
                for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                    if (jsonData["tileData"][x][y] == 1) {
                        tileData[x][y] = 4; // Set to the fifth tile texture
                    } else {
                        tileData[x][y] = 10; // Set to blank tile
                    }
                }
            }
            fileStream.close(); // Close the file stream after reading
            jsonData.clear(); // Clear the JSON data to free up memory

            // Create and add a rectangle to the tileRectangles vector for each tile in the grid
            for (int x = 0; x <  TILE_GRID_SIZE_X; x++) {
                for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                    if (tileData[x][y] == 10) {continue;} // Skip blank tiles
                    Rectangle tileRect;
                    tileRect.x = x * (windowSize.y / TILE_GRID_SIZE_X);
                    tileRect.y = y * (windowSize.y / TILE_GRID_SIZE_Y);
                    tileRect.width = windowSize.y / TILE_GRID_SIZE_X;
                    tileRect.height = windowSize.y / TILE_GRID_SIZE_Y;
                    tileRectangles.push_back(tileRect);
                }
            }
        } else {
            std::cout << "Error: Invalid file format. Expected a JSON file in creation of LevelTiles.\n";
            globalShutoff = true; // Set globalShutoff to true to indicate an error
        }
        tileDataRecalculate();
#if developerMode
        std::cout << "\nLeveldata accosiated with: " << levelJSON << " (rotated)\n";
        for (int x = 0; x < TILE_GRID_SIZE_X; x++) {
            std::cout << "\n";
            for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                std::cout << " \"" << int(tileData[x][y]) << "\" ";
            }
        }
        std::cout << "\n" << std::endl;
#endif
    }

    // Constructor to load textures and manually initialize tileData
    LevelTiles(TileMap tileMap) : tileMap(tileMap) {
        for (int x = 0; x < TILE_GRID_SIZE_X; x++) {
            for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                tileData[x][y] = 10; // Initialize all tiles to be blank (represented by 10)
            }
        }
#if developerMode
        // Create and add a rectangle to the tileRectangles vector for each tile in the grid
        for (int x = 0; x <  TILE_GRID_SIZE_X; x++) {
            for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                if (tileData[x][y] == 10) {continue;} // Skip blank tiles
                Rectangle tileRect;
                tileRect.x = x * (windowSize.y / TILE_GRID_SIZE_X);
                tileRect.y = y * (windowSize.y / TILE_GRID_SIZE_Y);
                tileRect.width = windowSize.y / TILE_GRID_SIZE_X;
                tileRect.height = windowSize.y / TILE_GRID_SIZE_Y;
                tileRectangles.push_back(tileRect);
            }
        }
#endif
    }
};

// Class representing a level in the game
class Level {
private:
    Texture2D levelBackgroundTexture; // Background texture for the level (No effect on gameplay)
public:
    LevelTiles levelTiles; // Instance of LevelTiles to manage tile data
    LevelCoins levelCoins; // Instance of LevelCoins to manage coins in the level

    // Returns the total amount of coins in the level
    std::size_t totalCoins() {
        return levelCoins.totalCoins();
    }

    // Method to render the level
    void render() {
        gamedraw::DrawTexture(levelBackgroundTexture, 0, 0, WHITE);
        levelTiles.render();
        levelCoins.render();
#if developerMode
    for (int i = 0; i < levelTiles.tileRectangles.size(); i++) {
        gamedraw::DrawRectangleLines(levelTiles.tileRectangles.at(i), WHITE);
    }
#endif
    }

    /*Default constructor to initialize a level. Pass the path for the background texture for the level (No effect on gameplay),
    pass the path for the first tile in the folder where the 9 tiles are stored,
    pass the path for the .json with the data for tile placement for the level. */
    Level(const char* backgroundTexturePath, const char* tileMap, const char* mapJSON)
    : levelBackgroundTexture(
        loadTexture(backgroundTexturePath, windowSize.y, windowSize.y)
    ),
      levelTiles(
        TileMap(tileMap),
        mapJSON
    ),
      levelCoins(LevelCoins(mapJSON)
    ) {}
};

extern std::vector<Level> levels;

// Enumeration for the four possible directions a character can move and have collisions in in the game
enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

// Class representing a character in the game, used for both NPCs and Players
class Character {
private:
    float xMovementRemainder = 0.0f;
    float yMovementRemainder = 0.0f;

protected:
    Texture2D characterTexture; // Texture drawn when the character is rendered
    ObjectPosition characterPosition; // Current position of the character
    ObjectPosition defaultPosition; // Default position of the character, used for resetting

    Rectangle characterRectangle; // Rectangle used for main collision detection
    Rectangle bottomRectangle; // Rectangle used for bottom collision detection
    Rectangle topRectangle; // Rectangle used for top collision detection
    Rectangle leftRectangle; // Rectangle used for left collision detection
    Rectangle rightRectangle; // Rectangle used for right collision detection

    float formFactor = 0.1f; // Formfacter for the character, used in calculation of air resistance.

    // Constructs the collision rectangles based on the character's current position. Including the position and size.
    void constructCollisionRectangles() {
        // Main
        characterRectangle.width = windowSize.y / TILE_GRID_SIZE_X;
        characterRectangle.height = windowSize.y / TILE_GRID_SIZE_Y;
        // Bottom
        bottomRectangle.width = windowSize.y / TILE_GRID_SIZE_X - 2;
        bottomRectangle.height = 10;
        // Top
        topRectangle.width = windowSize.y / TILE_GRID_SIZE_X - 2;
        topRectangle.height = 10;
        // Left
        leftRectangle.width = 10;
        leftRectangle.height = windowSize.y / TILE_GRID_SIZE_Y - 2;
        // Right
        rightRectangle.width = 10;
        rightRectangle.height = windowSize.y / TILE_GRID_SIZE_Y - 2;

        recalculateCollisionRectangles();
    }

    // Recalculates all of the collision rectangles based on the character's current position
    void recalculateCollisionRectangles() {
        // Main
        characterRectangle.x = characterPosition.x_position;
        characterRectangle.y = characterPosition.y_position;
        // Bottom
        bottomRectangle.x = characterPosition.x_position + 1;
        bottomRectangle.y = characterPosition.y_position + characterRectangle.height + 1 - bottomRectangle.height;
        // Top
        topRectangle.x = characterPosition.x_position + 1;
        topRectangle.y = characterPosition.y_position - topRectangle.height - 1 + topRectangle.height;
        // Left
        leftRectangle.x = characterPosition.x_position - leftRectangle.width - 1 + leftRectangle.width;
        leftRectangle.y = characterPosition.y_position + 1;
        // Right
        rightRectangle.x = characterPosition.x_position + characterRectangle.width + 1 - rightRectangle.width;
        rightRectangle.y = characterPosition.y_position + 1;
    }

    // Checks if the character is in contact with the floor or any tiles in the level. Pass the Direction you want to check for contact in as a parameter.
    bool contact(Direction dir) {
        const auto level = levels.at(int(currentLevel));
        switch (dir) {
            case UP:
                for (const auto& tileRect : level.levelTiles.tileRectangles) {
                    if (CheckCollisionRecs(topRectangle, tileRect)) {
                        return true;
                    }
                }
                break;
            case DOWN:
                for (const auto& tileRect : level.levelTiles.tileRectangles) {
                    if (CheckCollisionRecs(bottomRectangle, tileRect)) {
                        return true;
                    }
                }
                break;
            case LEFT:
                for (const auto& tileRect : level.levelTiles.tileRectangles) {
                    if (CheckCollisionRecs(leftRectangle, tileRect)) {
                        return true;
                    }
                }
                break;
            case RIGHT:
                for (const auto& tileRect : level.levelTiles.tileRectangles) {
                    if (CheckCollisionRecs(rightRectangle, tileRect)) {
                        return true;
                    }
                }
                break;
        }
        return false;
    }

    // Apply a change of acceleration
    void accChange(ObjectPosition& tempMove, float deltaTime) {
        const bool onGround = contact(DOWN);

        // Acceleration
        characterPosition.x_velocity += tempMove.x_acceleration;
        characterPosition.y_velocity += tempMove.y_acceleration;

        // Gravity
        if (onGround) {
            if (characterPosition.y_velocity > 0) {
                characterPosition.y_velocity = 0;
            }
        } else {
            characterPosition.y_velocity += GRAVITY;
        }

        // Friction (x-axis only)
        if (onGround) {
            int direction = characterPosition.x_velocity > 0 ? FRICTION : -FRICTION;
            if (std::abs(direction) >= std::abs(characterPosition.x_velocity)) {
                characterPosition.x_velocity = 0;
            } else {
                characterPosition.x_velocity -= direction;
            }
        }

        // Air resistance
        const float xDrag = formFactor * AIRRESISTANCE * characterPosition.x_velocity * std::abs(characterPosition.x_velocity) * deltaTime;
        if (std::abs(xDrag) >= std::abs(characterPosition.x_velocity)) {
            characterPosition.x_velocity = 0;
        } else {
            characterPosition.x_velocity -= xDrag;
        }
        if (!onGround) {
            const float yDrag = formFactor * AIRRESISTANCE * characterPosition.y_velocity * std::abs(characterPosition.y_velocity) * deltaTime;
            if (std::abs(yDrag) >= std::abs(characterPosition.y_velocity)) {
                characterPosition.y_velocity = 0;
            } else {
                characterPosition.y_velocity -= yDrag;
            }
        }
    }

    // Default move function
    void move() {
        const float deltaTime = GetFrameTime();

        // Position x
        if (characterPosition.x_velocity == 0) {
            xMovementRemainder = 0.0f;
        }
        const float xDistance = characterPosition.x_velocity * deltaTime + xMovementRemainder;
        int xMovement = static_cast<int>(xDistance);
        xMovementRemainder = xDistance - xMovement;
        const int xDirection = xMovement > 0 ? 1 : -1;
        for (int remaining = xMovement; remaining != 0; remaining -= xDirection) {
            const int nextX = characterPosition.x_position + xDirection;
            const Rectangle nextRectangle{
                float(nextX),
                float(characterPosition.y_position),
                characterRectangle.width,
                characterRectangle.height
            };

            bool foundCollision = false;
            for (const Rectangle& tileRect : levels.at(int(currentLevel)).levelTiles.tileRectangles) {
                if (CheckCollisionRecs(nextRectangle, tileRect)) {
                    if (xDirection > 0) {
                        characterPosition.x_position = int(tileRect.x - characterRectangle.width);
                    } else {
                        characterPosition.x_position = int(tileRect.x + tileRect.width);
                    }
                    characterPosition.x_velocity = 0;
                    xMovementRemainder = 0.0f;
                    foundCollision = true;
                    break;
                }
            }
            if (foundCollision) {
                break;
            }
            characterPosition.x_position = nextX;
        }

        // Position y
        if (characterPosition.y_velocity == 0) {
            yMovementRemainder = 0.0f;
        }
        const float yDistance = characterPosition.y_velocity * deltaTime + yMovementRemainder;
        int yMovement = static_cast<int>(yDistance);
        yMovementRemainder = yDistance - yMovement;
        const int yDirection = yMovement > 0 ? 1 : -1;
        for (int remaining = yMovement; remaining != 0; remaining -= yDirection) {
            const int nextY = characterPosition.y_position + yDirection;
            const Rectangle nextRectangle{
                float(characterPosition.x_position),
                float(nextY),
                characterRectangle.width,
                characterRectangle.height
            };

            bool foundCollision = false;
            for (const Rectangle& tileRect : levels.at(int(currentLevel)).levelTiles.tileRectangles) {
                if (CheckCollisionRecs(nextRectangle, tileRect)) {
                    if (yDirection > 0) {
                        characterPosition.y_position = int(tileRect.y - characterRectangle.height);
                    } else {
                        characterPosition.y_position = int(tileRect.y + tileRect.height);
                    }
                    characterPosition.y_velocity = 0;
                    yMovementRemainder = 0.0f;
                    foundCollision = true;
                    break;
                }
            }
            if (foundCollision) {
                break;
            }
            characterPosition.y_position = nextY;
        }
#if developerMode
        // Debugging output for character position and velocity.
        std::cout << "x_velocity: " << characterPosition.x_velocity << ", y_velocity: " << characterPosition.y_velocity << "\n";
        std::cout << "x_position: " << characterPosition.x_position << ", y_position: " << characterPosition.y_position << "\n";
#endif
        // Wall detection
        if (characterPosition.x_position < 0) {
            characterPosition.x_position = 0;
            characterPosition.x_velocity = 0;
            xMovementRemainder = 0.0f;
        } else if (characterPosition.x_position > windowSize.y - characterRectangle.width) {
            characterPosition.x_position = windowSize.y - characterRectangle.width;
            characterPosition.x_velocity = 0;
            xMovementRemainder = 0.0f;
        }
        recalculateCollisionRectangles();
    }
public:
    // Returns the collision rectangle
    Rectangle characterRectangleReturn() {
        return characterRectangle;
    }
    // Resets the character to its default position and clears acceleration
    void reset() {
        characterPosition = defaultPosition;
        characterPosition.clearAcceleration();
        xMovementRemainder = 0.0f;
        yMovementRemainder = 0.0f;
        recalculateCollisionRectangles();
    }

    // Render the Character
    void render() {
        gamedraw::DrawTexture(characterTexture, characterRectangle.x, characterRectangle.y, WHITE);
#if developerMode
        gamedraw::DrawRectangleLines(characterRectangle, RED);
        gamedraw::DrawRectangleLines(bottomRectangle, RED);
        gamedraw::DrawRectangleLines(topRectangle, RED);
        gamedraw::DrawRectangleLines(leftRectangle, RED);
        gamedraw::DrawRectangleLines(rightRectangle, RED);
#endif
    }
};

// Class representing a non-player character (NPC) in the game
class NPC : public Character {
private:
    bool hostile; // Wether or not the player should die when they come in contact
    // Store the program for how the npc should move
public:
// Move program
    void move() {

    }
    // Default constructor
    NPC(const char* characterTexturePath, int startX, int startY, bool hostile = false) : hostile(hostile) {
        characterTexture = loadTexture(characterTexturePath, windowSize.y / TILE_GRID_SIZE_X, windowSize.y / TILE_GRID_SIZE_Y);
        defaultPosition.x_position = startX;
        defaultPosition.y_position = startY;
        characterPosition = defaultPosition;
        constructCollisionRectangles();
    }
};

// Class representing a player character in the game. Currently only supports one player, but can be expanded to support more players in the future.
class Player : public Character {
private:
    ObjectPosition tempMove; // Temporary variable used for movement calculations
    float inputTimer = 0.0f; // Timer used to limit the frequency of input updates
    const float inputDelay = 0.05f; // Delay between input updates in seconds
public:
    // Input handling for the player
    void input() {
        inputTimer += GetFrameTime();
        //std::cout << "MoveTimer: " << moveTimer << "\n";
        if (inputTimer < inputDelay) {return;}

        const float deltaTime = inputTimer;
        inputTimer = 0.0f;

        tempMove.clearAll();

        if (contact(DOWN)) { // On-ground movement
            if (IsKeyDown(KEY_D)) {
                tempMove.x_acceleration += playerAcceleration;
            }
            if (IsKeyDown(KEY_A)) {
                tempMove.x_acceleration -=  playerAcceleration;
            }
            if (IsKeyDown(KEY_SPACE)) {
                tempMove.y_acceleration -= 500;
            }
        } else { // In-air movement
            if (IsKeyDown(KEY_D)) {
                tempMove.x_acceleration += playerAcceleration / 10;
            }
            if (IsKeyDown(KEY_A)) {
                tempMove.x_acceleration -=  playerAcceleration / 10;
            }
        }
#if developerMode
        if (IsKeyDown(KEY_S)) {
            tempMove.y_acceleration += playerAcceleration;
        } 
        if (IsKeyDown(KEY_W)) {
            tempMove.y_acceleration -= GRAVITY + playerAcceleration;
        }

        std::cout << "Top: " << contact(UP) << " Bottom: " << contact(DOWN) << " Left: " << contact(LEFT) << " Right: " << contact(RIGHT) << "\n\n";
#endif
        accChange(tempMove, deltaTime);
    }

    void move() {
        Character::move();
    }

    // Default constructer
    Player(const char* characterTexturePath, int startX, int startY) {
        characterTexture = loadTexture(characterTexturePath, windowSize.y / TILE_GRID_SIZE_X, windowSize.y / TILE_GRID_SIZE_Y);
        defaultPosition.x_position = startX;
        defaultPosition.y_position = startY;
        characterPosition = defaultPosition;
        constructCollisionRectangles();
    }
};

extern std::vector<NPC> NPCs;
extern std::vector<Player> players;