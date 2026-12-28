#include "settingsApplications.hpp"
#include "raylib.h"
#include "globalSettings.hpp"
#include "globalFunc.hpp"
#include "dropDown.hpp"
#include "butten.hpp"

#include <string>
#include <vector>
#include <iostream>
#include <cstdint>
#include <fstream>
#include <nlohmann/json.hpp>

static uint8_t openWindow; // Currently open window in teh sidemenu
static bool firstLaunch = true; // 
static Vector2 mouse; // Mouse Position
static nlohmann::json settingsFile;

// An Itemin the sidemenu
class sideMenuItem {
public:
#define padding 500
    std::string menuName;
    uint8_t menuNum;
    Rectangle rec;
    int fontSize;

    // Changet he currently open window the this menuitem
    void open() {
        openWindow = menuNum;
    }

    // Render the menuitem
    void render() {
        if (CheckCollisionPointRec(GetMousePosition(), rec)) {
            DrawRectangleRounded(rec, 0.4f, 10, GRAY);
        }
        DrawText(menuName.c_str(), rec.x + windowSize.y / padding * 2, rec.y + windowSize.y / padding, fontSize, secondaryColor);
    }

    // Set the position of the menuItem
    void setPosition(int x, int y) {
        rec.x = x;
        rec.y = y;
    }

    // Default constructer
    sideMenuItem(int num, std::string name, int posX = -1, int posY = -1) 
    : menuNum(num), menuName(name) {
        if (posX != -1) {
            rec.x = posX;
        } else {
            rec.x = windowSize.x / 60;
        }
        if (posY != -1) {
            rec.y = posY;
        }
        rec.width = 200;
        rec.height = windowSize.y / 30;
        fontSize = windowSize.y / 30 - (windowSize.y / padding * 2);
    }
};

static std::vector<sideMenuItem> sideMenu; // Vector of the menus listed in the sideMenu

// Applys all changes to relavant .json files.
static void applySettings() {
    std::cout << "Apply function called\n";
}

static Butten applyButten(windowSize.x / 60, windowSize.y - (windowSize.y / 60) - 15 - 5 * 2, 15, "Apply", applySettings, 0.5f, 10, 5, secondaryColor);

// Input for the whole application
static bool input() {
    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_C)) {
        openApplication = 0;
        return true;
    }
    mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        switch (openWindow) {
            case 1:
            //Input here
            break;
        }
    
        for (sideMenuItem i : sideMenu) {
            if (CheckCollisionPointRec(mouse, i.rec)) {
                i.open();
                break;
            }
        }
        applyButten.registerInput();
    }
    return false;
}

// Creates the displaymenus options
static void createDisplayMenuOptions() {
   
}

// creates the sidemenu vector
static void createSideMenu() {
    applyButten.changePosition(windowSize.x / 60, windowSize.y - (windowSize.y / 60) - 15 - 2 * 5);
    sideMenu.clear();
    sideMenu.push_back(sideMenuItem(0, "Display"));
    sideMenu.push_back(sideMenuItem(1, "Other"));

    for (int i = 0; i < sideMenu.size(); i++) {
        sideMenu.at(i).setPosition(windowSize.x / 60, i * (windowSize.y / 30) + i * 5 + windowSize.x / 60);
    }

}

// Draws the sidemenu
static void renderSideMenu() {
    for (sideMenuItem& menuItem : sideMenu) {
        menuItem.render();
    }
    applyButten.draw();
    DrawLine(windowSize.x / 5, 0, windowSize.x / 5, windowSize.y, secondaryColor);
}

// Renders the welcome screen
static void renderMainMenu() {
    DrawCenteredText("Welcome to the Settings app", windowSize.x / 2, windowSize.y / 2, 40, secondaryColor);
}

// Renders the displaymenu
static void renderDisplayMenu() {
    DrawCenteredText("Welcome to the displaysettings menu", windowSize.x / 2, windowSize.y / 2, 40, secondaryColor);
}

// Renders a theoretical "other" menu
static void renderOtherMenu() {
    DrawCenteredText("Welcome to the othersettings menu", windowSize.x / 2, windowSize.y / 2, 40, secondaryColor);
}

// Function called at the start to create and set up variables
static void launchFunc() {
    if (std::fstream("settings_files/settings.json").good()) {
        std::ifstream inFile("settings_files/settings.json");
        settingsFile = nlohmann::json::parse(inFile, nullptr, false);
    }
    createSideMenu();
    createDisplayMenuOptions();
}

// Function called at the end to delete variables and free memory
static void closeFunc() {
    settingsFile.clear();
}

// Main apllication function
void runSettingsApplication() {
    if (firstLaunch) {launchFunc(); firstLaunch = false;}

    if (input() || openApplication == 0) {firstLaunch = true; return;}

    ClearBackground(primaryColor);
    switch (openWindow) {
        case 0: renderDisplayMenu(); break;
        case 1: renderOtherMenu(); break;
        default: renderMainMenu(); break;
    }
    renderSideMenu();

    if (openApplication == 0) {firstLaunch = true; return;}
}