#include "raylib.h"
#include "globalFunc.hpp"
#include "globalSettings.hpp"

#include <fstream>
#include <iostream>
#include <limits>
#include <nlohmann/json.hpp>

std::vector<application> desktop; // Vector of all applications for the Applauncher
int openApplication; // Current open application in std::vector<application> desktop

ScreenPosition windowSize; // Size of the created window
bool globalShutoff; // Global flag to shut down the program. Both emergency and normal shutdown
Color primaryColor = { 255, 255, 255, 255 }; // The primary color. Background etc.
Color secondaryColor = { 0, 0, 0, 255 }; // The secondary color. Text etc.

// First function called to import vital informatation to start the program
void importApplauncherSettings() {
    using json = nlohmann::json;
    bool foundWidth = false, foundHeight = false;
    
    std::ifstream importFile("settings_files/settings.json");

    if (!importFile.is_open()) {
        std::cout << "Failed to open settings file\n";
        importFile.close();
    } else {
        json settingsFile = json::parse(importFile);
        if (settingsFile.contains("resolution")) {
            if (settingsFile["resolution"].contains("x")) {
                windowSize.x = settingsFile["resolution"]["x"];
                foundWidth = true;
            }
            if (settingsFile["resolution"].contains("y")) {
                windowSize.y = settingsFile["resolution"]["y"];
                foundHeight = true;
            }
        }
        if (foundHeight && foundWidth) {return;}
    }
    
    // If either height or width weren't found ask the user for their resolution. Always reached on first launch.
    do {
        int resolutionSelection;
        std::cout << "\nNo settings found, or incomple settings found.\n";
        do {
            std::cout << "Please select your monitor size:\n"
                    << "1. Autodetect\n"
                    << "2. 1280/720 (720p)\n"
                    << "3. 1920/1080 (1080p)\n"
                    << "4. 2560/1440 (1440p)\n\n"
                    << "Select here: ";
            std::cin >> resolutionSelection;
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Please enter an integer (whole number)\n";
            }
        } while (std::cin.fail());

        switch (resolutionSelection) {
            case 1: {
                if (GetMonitorCount() != 0) {
                    windowSize.x = GetMonitorWidth(0);
                    windowSize.y = GetMonitorHeight(0);
                } else {
                    std::cout << "Multible or no moniters detected, autodetct not avaliable. Try again.\n";
                }
                break;
            }
            case 2: windowSize.x = 1280; windowSize.y = 720; break;
            case 3: windowSize.x = 1920; windowSize.y = 1080; break;
            case 4: windowSize.x = 2560; windowSize.y = 1440; break;
        }
    } while (GetMonitorCount() != 0);

    // Print resolutions to settingsfile.
    std::ofstream outputFile("settings_files/settings.json");

    if (!outputFile.is_open()) {
        globalShutoff = true;
        return;
    }

    json settings;

    settings["resolution"]["x"] = windowSize.x;
    settings["resolution"]["y"] = windowSize.y;

    outputFile << settings.dump(2);
}