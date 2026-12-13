#pragma once
#include "raylib.h"
#include "globalFunc.hpp"
#include "globalSettings.hpp"

#include <vector>
#include <cstdint>
#include <iostream>
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>

#define playerAcceleration 1 // Define the player acceleration in pixels per 0.5 seconds squared
#define GRAVITY 10 // Define the gravity constant for the game, in pixels per 0.5 seconds squared
#define FRICTION 1 // Define the friction constant for the game, in greek my

#define TILE_GRID_SIZE_X 10 // Define the size of a tile grid in a level
#define TILE_GRID_SIZE_Y 10 // Define the size of a tile grid in a level

extern uint8_t currentLevel;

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
            tileTextures[0] = loadTexture("assets/game/1debug.png", windowSize.x / TILE_GRID_SIZE_X, windowSize.y / TILE_GRID_SIZE_Y);
            for (int i = 1; i <= 9; i++) {
                filePath[filePath.size() - 5] = static_cast<char>('0' + i);
                tileTextures[i] = loadTexture(filePath.c_str(), windowSize.x / TILE_GRID_SIZE_X, windowSize.y / TILE_GRID_SIZE_Y);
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
                    DrawTexture(tileMap.at(tileData[x][y]), x * (windowSize.x / TILE_GRID_SIZE_X), y * (windowSize.y / TILE_GRID_SIZE_Y), WHITE);
                }
            }
        }
    }

    // Constructor to load textures and initialize tileData from a file
    LevelTiles(TileMap tileMap, const char* file) : tileMap(tileMap) {
        std::string filePath = file ? file : "";
        if (filePath.size() >= 5 && filePath.compare(filePath.size() - 5, 5, ".json") == 0) {
            // Load tile data from the specified file
            // Implement tile data loading logic here so that a true is set to "1" in tileData and false is set to "10" in tileData for each tile based on the file content
            std::ifstream fileStream(file);
            nlohmann::json jsonData = nlohmann::json::parse(fileStream, nullptr, false);

            for (int x = 0; x < TILE_GRID_SIZE_X; x++) {
                for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                    if (jsonData["tileData"][x][y] == true) {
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
                    tileRect.x = x * (windowSize.x / TILE_GRID_SIZE_X);
                    tileRect.y = y * (windowSize.y / TILE_GRID_SIZE_Y);
                    tileRect.width = windowSize.x / TILE_GRID_SIZE_X;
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
        std::cout << "\n\nLeveldata accosiated with: " << file << " (rotated)\n";
        for (int x = 0; x < TILE_GRID_SIZE_X; x++) {
            std::cout << "\n";
            for (int y = 0; y < TILE_GRID_SIZE_Y; y++) {
                std::cout << " \"" << int(tileData[x][y]) << "\" ";
            }
        }
        std::cout << std::endl;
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
                tileRect.x = x * (windowSize.x / TILE_GRID_SIZE_X);
                tileRect.y = y * (windowSize.y / TILE_GRID_SIZE_Y);
                tileRect.width = windowSize.x / TILE_GRID_SIZE_X;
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
    
    // Method to render the level
    void render() {
        DrawTexture(levelBackgroundTexture, 0, 0, WHITE);
        levelTiles.render();
    }

    /*Default constructor to initialize a level. Pass the path for the background texture for the level (No effect on gameplay),
    pass the path for the first tile in the folder where the 9 tiles are stored,
    pass the path for the .json with the data for tile placement for the level. */
    Level(const char* backgroundTexturePath, const char* tileMapPath, const char* levelTilesPath)
    : levelBackgroundTexture(
        loadTexture(backgroundTexturePath, windowSize.x, windowSize.y)
    ),
      levelTiles(
        TileMap(tileMapPath),
        levelTilesPath
    ) {}
};

extern std::vector<Level> levels;

// The positions and accelerations of a character in the game, used for both NPCs and Players
class CharacterPosition {
public:
    int x_position; // x-position
    int y_position; // y-position

    int x_velocity; // velocity in x
    int y_velocity; // velocity in y

    int x_acceleration; // acceleration in x
    int y_acceleration; // acceleration in y
 
    // Clears the acceleration values
    void clearAcceleration() {
        x_acceleration = 0;
        y_acceleration = 0;
    }

    // Clears the velocity values
    void clearVelocity() {
        x_velocity = 0;
        y_velocity = 0;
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
    CharacterPosition(int x_position = 0, int y_position = 0, int x_velocity = 0, int y_velocity = 0, int x_acceleration = 0, int y_acceleration = 0)
    : x_position(x_position), y_position(y_position), x_velocity(x_velocity), y_velocity(y_velocity), x_acceleration(x_acceleration), y_acceleration(y_acceleration) {}
};

// Enumeration for the four possible directions a character can move and have collisions in in the game
enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

// Class representing a character in the game, used for both NPCs and Players
class Character {
protected:
    Texture2D characterTexture; // The texture drawn when the character is rendered
    CharacterPosition characterPosition; // The current position of the character
    CharacterPosition defaultPosition; // The default position of the character, used for resetting

    Rectangle characterRectangle; // The rectangle used for main collision detection
    Rectangle bottomRectangle; // The rectangle used for bottom collision detection
    Rectangle topRectangle; // The rectangle used for top collision detection
    Rectangle leftRectangle; // The rectangle used for left collision detection
    Rectangle rightRectangle; // The rectangle used for right collision detection

    // Constructs the collision rectangles based on the character's current position. Including the position and size.
    void constructCollisionRectangles() {
        // Main
        characterRectangle.width = windowSize.x / TILE_GRID_SIZE_X;
        characterRectangle.height = windowSize.y / TILE_GRID_SIZE_Y;
        // Bottom
        bottomRectangle.width = windowSize.x / TILE_GRID_SIZE_X - 2;
        bottomRectangle.height = 10;
        // Top
        topRectangle.width = windowSize.x / TILE_GRID_SIZE_X - 2;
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

    // Default move function
    void move(CharacterPosition& tempMove) {
        // Acceleration
        characterPosition.x_acceleration += tempMove.x_acceleration;
        characterPosition.y_acceleration += tempMove.y_acceleration;

        // Velocity
        characterPosition.x_velocity += characterPosition.x_acceleration;
        characterPosition.y_velocity += characterPosition.y_acceleration;

        // Position x
        const int xDirection = characterPosition.x_velocity > 0 ? 1 : -1;
        for (int remaining = characterPosition.x_velocity; remaining != 0; remaining -= xDirection) {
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
                    characterPosition.x_acceleration = 0;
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
        const int yDirection = characterPosition.y_velocity > 0 ? 1 : -1;
        for (int remaining = characterPosition.y_velocity; remaining != 0; remaining -= yDirection) {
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
                    characterPosition.y_acceleration = 0;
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
        // Debugging output for character position, velocity, and acceleration
        std::cout << "x_acceleration: " << characterPosition.x_acceleration << ", y_acceleration: " << characterPosition.y_acceleration << "\n";
        std::cout << "x_velocity: " << characterPosition.x_velocity << ", y_velocity: " << characterPosition.y_velocity << "\n";
        std::cout << "x_position: " << characterPosition.x_position << ", y_position: " << characterPosition.y_position << "\n";
#endif
        if (characterPosition.x_position < 0) {
            characterPosition.x_position = 0;
            characterPosition.x_velocity = 0;
            characterPosition.x_acceleration = 0;
        } else if (characterPosition.x_position > windowSize.x - characterRectangle.width) {
            characterPosition.x_position = windowSize.x - characterRectangle.width;
            characterPosition.x_velocity = 0;
            characterPosition.x_acceleration = 0;
        }
        if (characterPosition.y_position < 0) {
            characterPosition.y_position = 0;
            characterPosition.y_velocity = 0;
            characterPosition.y_acceleration = 0;
        } else if (characterPosition.y_position > windowSize.y - characterRectangle.height) {
            characterPosition.y_position = windowSize.y - characterRectangle.height;
            characterPosition.y_velocity = 0;
            characterPosition.y_acceleration = 0;
        }
        recalculateCollisionRectangles();
    }
public:
    // Resets the character to its default position and clears acceleration
    void reset() {
        characterPosition = defaultPosition;
        characterPosition.clearAcceleration();
        recalculateCollisionRectangles();
    }

    // Render the Character
    void render() {
        DrawTexture(characterTexture, characterRectangle.x, characterRectangle.y, WHITE);
#if developerMode
        DrawRectangleLines(characterRectangle.x, characterRectangle.y, characterRectangle.width, characterRectangle.height, RED);
        DrawRectangleLines(bottomRectangle.x, bottomRectangle.y, bottomRectangle.width, bottomRectangle.height, RED);
        DrawRectangleLines(topRectangle.x, topRectangle.y, topRectangle.width, topRectangle.height, RED);
        DrawRectangleLines(leftRectangle.x, leftRectangle.y, leftRectangle.width, leftRectangle.height, RED);
        DrawRectangleLines(rightRectangle.x, rightRectangle.y, rightRectangle.width, rightRectangle.height, RED);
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
        characterTexture = loadTexture(characterTexturePath, windowSize.x / TILE_GRID_SIZE_X, windowSize.y / TILE_GRID_SIZE_Y);
        defaultPosition.x_position = startX;
        defaultPosition.y_position = startY;
        characterPosition = defaultPosition;
        constructCollisionRectangles();
    }
};

// Class representing a player character in the game. Currently only supports one player, but can be expanded to support more players in the future.
class Player : public Character {
private:
    CharacterPosition tempMove; // Temporary variable used for movement calculations
    float moveTimer; // Timer used to limit the frequency of movement updates
    const float moveDelay = 0.05f; // Delay between movement updates in seconds
public:
    // Input handling for the player
    void inputMove() {
        moveTimer += GetFrameTime();
        //std::cout << "MoveTimer: " << moveTimer << "\n";
        if (moveTimer < moveDelay) {return;}

        moveTimer = 0.0f;

        tempMove.clearAll();

        characterPosition.y_acceleration += GRAVITY;

        if (IsKeyDown(KEY_D)) {
            tempMove.x_acceleration += playerAcceleration;
        } else if (characterPosition.x_acceleration > 0) {
            tempMove.x_acceleration -= characterPosition.x_acceleration;
        }
        if (IsKeyDown(KEY_A)) {
            tempMove.x_acceleration -=  playerAcceleration;
        } else if (characterPosition.x_acceleration < 0) {
            tempMove.x_acceleration += characterPosition.x_acceleration;
        }
#if developerMode
        if (IsKeyDown(KEY_KP_2)) {
            tempMove.y_acceleration += playerAcceleration;
        } 
        if (IsKeyDown(KEY_KP_8)) {
            tempMove.y_acceleration -= GRAVITY + playerAcceleration;
        }
#endif
        move(tempMove);
        std::cout << "Top: " << contact(UP) << " Bottom: " << contact(DOWN) << " Left: " << contact(LEFT) << " Right: " << contact(RIGHT) << "\n\n";
    }

    // Default constructer
    Player(const char* characterTexturePath, int startX, int startY) {
        characterTexture = loadTexture(characterTexturePath, windowSize.x / TILE_GRID_SIZE_X, windowSize.y / TILE_GRID_SIZE_Y);
        defaultPosition.x_position = startX;
        defaultPosition.y_position = startY;
        characterPosition = defaultPosition;
        constructCollisionRectangles();
    }
};

extern std::vector<NPC> NPCs;
extern std::vector<Player> players;