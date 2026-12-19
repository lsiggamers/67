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

static int test;

static uint8_t openWindow;
static int sideMenuItemWidth, mouseX, mouseY;
static bool firstLaunch = true;


class sideMenuItem {
    private:
    public:
    std::string menuName;
    uint8_t menuNum;
    ScreenPosition menuPosition;

    void open() {
        openWindow = menuNum;
    }

    void setPosition(int x, int y) {
        menuPosition.x = x;
        menuPosition.y = y;
    }

    sideMenuItem() {};

    sideMenuItem(int num, std::string name) {
        menuNum = num;
        menuName = name;
    }
};


static std::vector<sideMenuItem> sideMenu;

// Applys all changes to relavant .json files.
static void applySettings() {
    std::cout << "Apply function called\n";
}

static DropdownMenu<int> displayMenuOptions(&test);
static Butten applyButten(windowSize.x / 60, windowSize.y - (windowSize.y / 60) - 15 - 5 * 2, 15, "Apply", applySettings, 0.5f, 10, 5, secondaryColor);

static void input() {
    mouseX = GetMouseX();
        mouseY = GetMouseY();
    switch (openWindow) {
        case 1:
        //Input here
        default:
        break;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        for (sideMenuItem i : sideMenu) {
            if (mouseX > i.menuPosition.x && mouseX < i.menuPosition.x + MeasureText(i.menuName.c_str(), windowSize.y / 50) && mouseY > i.menuPosition.y && mouseY < i.menuPosition.y + windowSize.y / 50) {
                i.open();
                break;
            }
        }
        applyButten.registerInput();
    }
    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_C)) {
        openApplication = 0;
    }
}


static void createDisplayMenuOptions() {
    displayMenuOptions.appendOption(DropdownMenuItem<int>("Option 1", 1));
    displayMenuOptions.appendOption(DropdownMenuItem<int>("Option 2", 2));
}


static void createSideMenu() {
    applyButten.changePosition(windowSize.x / 60, windowSize.y - (windowSize.y / 60) - 15 - 2 * 5);
    sideMenu.clear();
    sideMenu.push_back(sideMenuItem(0, "Display"));
    sideMenu.push_back(sideMenuItem(1, "Other"));

    for (int i = 0; i < sideMenu.size(); i++) {
        sideMenu.at(i).setPosition(windowSize.x / 60, i * (windowSize.y / 50) + i * 5 + windowSize.y / 19);
    }

}


static void renderSideMenu() {
    DrawText("Sidemenu:", windowSize.x / 100, windowSize.x / 100, windowSize.y / 30, BLACK);
    for (int i = 0; i < sideMenu.size(); i++) {
        DrawText(TextFormat("%s", sideMenu.at(i).menuName.c_str()), windowSize.x / 60, i * (windowSize.y / 50) + i * 5 + windowSize.y / 19, windowSize.y / 50, BLACK);
    }
    applyButten.draw();
    DrawLine(windowSize.x / 5, windowSize.y, windowSize.x / 5, 0, BLACK);
}


static void renderMainMenu() {
    DrawCenteredText("Welcome to the Settings app", windowSize.x / 2, windowSize.y / 2, 40, BLACK);
}


static void renderDisplayMenu() {
    DrawCenteredText("Welcome to the displaysettings menu", windowSize.x / 2, windowSize.y / 2, 40, BLACK);
    displayMenuOptions.draw(windowSize.x / 2, windowSize.y / 2, windowSize.y / 50, false, BLACK);
}


static void renderOtherMenu() {
    DrawCenteredText("Welcome to the othersettings menu", windowSize.x / 2, windowSize.y / 2, 40, BLACK);
}


void runSettingsApplication() {
    if (firstLaunch) {
        createSideMenu();
        createDisplayMenuOptions();
        firstLaunch = false;
    }
    input();
    ClearBackground(WHITE);
    switch (openWindow) {
        case 0: renderDisplayMenu(); break;
        case 1: renderOtherMenu(); break;
        default: renderMainMenu(); break;
    }
    renderSideMenu();
}