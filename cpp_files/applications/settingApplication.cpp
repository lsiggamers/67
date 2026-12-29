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

static uint8_t openWindow; // Currently open window in the sidemenu
static bool firstLaunch = true; // 
static Vector2 mouse; // Mouse Position
static nlohmann::json standardSettingsFile; // Template for what settings should be present

// An option in a menu
class SettingControl {

};

// An Item in the sidemenu
class SideMenuItem {
private:
    std::vector<SettingControl> settings;
public:
    std::string menuName;
    uint8_t menuNum;
    Rectangle rec;
    int fontSize;

    // Changet he currently open window the this menuitem
    void open() {
        openWindow = menuNum;
    }

    // Render the menuitem
    void sideMenuRender() {
        if (CheckCollisionPointRec(GetMousePosition(), rec)) {
            DrawRectangleRounded(rec, 0.4f, 10, GRAY);
        }
        DrawText(menuName.c_str(),
                rec.x + windowSize.y / 500 * 2,
                rec.y + windowSize.y / 500,
                fontSize,
                secondaryColor
            );
    }

    // Render the main page
    void pageRender() {
        
    }

    // Set the position of the menuItem
    void setPosition(int x, int y) {
        rec.x = x;
        rec.y = y;
    }

    // Default constructer
    SideMenuItem(int num,
                 const std::string& name,
                 const nlohmann::json& settingsJson)
        : menuNum(num), menuName(name) {

        if (settingsJson.is_array()) {
            settings.reserve(settingsJson.size());

            for (const auto& setting : settingsJson) {
                if (setting.is_object()) {
                    // settings.emplace_back(setting);
                }
            }
        }

        rec.width = 200;
        rec.height = windowSize.y / 30;
        fontSize = windowSize.y / 30 - (windowSize.y / 500 * 2);
    }
};

static std::vector<SideMenuItem> sideMenu; // Vector of the menus listed in the sideMenu

// Applys all changes to relavant .json files.
static void applySettings() {
    std::cout << "Apply function called\n"; // Temp untill actual func is created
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
    
        for (SideMenuItem& item : sideMenu) {
            if (CheckCollisionPointRec(mouse, item.rec)) {
                item.open();
                break;
            }
        }
        applyButten.registerInput();
    }
    return false;
}

// creates the sidemenu vector
static void createSideMenu() {
    applyButten.changePosition(windowSize.x / 60, windowSize.y - (windowSize.y / 60) - 15 - 2 * 5);
    sideMenu.clear();
    
    for (std::size_t i = 0; i < standardSettingsFile.size(); ++i) {
        const auto& item = standardSettingsFile.at(i);

        if (item.is_object() && item.contains("name") &&
            item["name"].is_string()) {
            sideMenu.emplace_back(
                static_cast<int>(i),
                item["name"].get<std::string>(),
                item.value("settings", nlohmann::json::array())
            );
        }
    }

    for (std::size_t i = 0; i < sideMenu.size(); i++) {
        sideMenu.at(i).setPosition(windowSize.x / 60, i * (windowSize.y / 30) + i * 5 + windowSize.x / 60);
    }

}

// Draws the sidemenu
static void renderSideMenu() {
    for (SideMenuItem& menuItem : sideMenu) {
        menuItem.sideMenuRender();
    }
    applyButten.draw();
    DrawLine(windowSize.x / 5, 0, windowSize.x / 5, windowSize.y, secondaryColor);
}

// Function called at the start to create and set up variables
static void launchFunc() {
    const std::string fileString = "assets/settingsApplication/settings.json";
    if (!std::fstream(fileString).good()) {
        openApplication = 0;
        return;
    }
    std::ifstream inFile(fileString);
    if (!inFile.is_open()) {
        openApplication = 0;
        return;
    }
    standardSettingsFile = nlohmann::json::parse(inFile, nullptr, false);
    if (standardSettingsFile.is_discarded() || !standardSettingsFile.is_array()) {
        openApplication = 0;
        standardSettingsFile.clear();
        return;
    }
    inFile.close();
    createSideMenu();
}

// Function called at the end to delete variables and free memory
static void closeFunc() {
    standardSettingsFile.clear();
}

// Main apllication function
void runSettingsApplication() {
    if (firstLaunch) {launchFunc(); firstLaunch = false;}

    if (input() || openApplication == 0) {firstLaunch = true; return;}

    ClearBackground(primaryColor);
    sideMenu.at(openWindow).pageRender();

    renderSideMenu();

    if (openApplication == 0) {firstLaunch = true; return;}
}