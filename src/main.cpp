#include "EmergencyServices.h"
#include "FileManager.h"
#include "Graph.h"
#include "Settings.h"
#include "UI.h"

#include <chrono>
#include <conio.h>
#include <string>
#include <thread>
#include <vector>
#include <windows.h>

using namespace std;

// Wait briefly after the first ESC press to distinguish:
// - Single ESC  -> open Settings
// - Double ESC  -> shut down application
static bool waitForSecondEsc() {
    const int checkIntervalMs = 20;
    const int maxWaitMs = 400;
    for (int elapsed = 0; elapsed < maxWaitMs; elapsed += checkIntervalMs) {
        if (_kbhit()) {
            int nextKey = _getch();
            if (nextKey == 27) { // Second ESC pressed consecutively
                return true;
            }
            // Any other key cancels the double-ESC check.
            return false;
        }
        this_thread::sleep_for(chrono::milliseconds(checkIntervalMs));
    }
    return false;
}

int main() {
    // Enable UTF-8 output so box-drawing borders and arrows display cleanly.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    colour(15);
    hideCursor();

    // Load saved airport road network silently, or initialize default if missing/corrupted.
    Graph airportGraph;
    string errMsg;
    if (!FileManager::loadNetwork(airportGraph, errMsg)) {
        airportGraph.loadDefaultNetwork();
        string saveErr;
        FileManager::saveNetwork(airportGraph, saveErr);
    }

    // Load last saved emergency services location silently, or default to vertex 0.
    int savedLocationId = 0;
    if (!FileManager::loadEmergencyLocation(airportGraph, savedLocationId, errMsg)) {
        savedLocationId = 0;
        string saveErr;
        FileManager::saveEmergencyLocation(savedLocationId, saveErr);
    }

    EmergencyServices emergency(airportGraph, savedLocationId);
    Settings settings(airportGraph);

    // Build the selectable main-screen location list dynamically from the graph.
    const vector<Location>& locations = airportGraph.getLocations();
    vector<string> locationNames;
    for (int i = 0; i < (int)locations.size(); i++) {
        locationNames.push_back(locations[i].name);
    }

    Menu locationMenu;
    locationMenu.setItems(locationNames);
    locationMenu.setChoice(0);

    string statusMessage = "";

    // Main screen loop: opens directly without any loading/splash screen.
    while (true) {
        locationMenu.renderLocationMenu(
            "MINT MAAR",
            emergency.getCurrentLocation(),
            statusMessage
        );
        statusMessage = "";

        int key = _getch();
        if (key == 0 || key == 224) {
            int ext = _getch();
            int total = (int)locations.size();
            if (ext == 72) { // UP arrow (wrap around)
                locationMenu.setChoice((locationMenu.getChoice() - 1 + total) % total);
            } else if (ext == 80) { // DOWN arrow (wrap around)
                locationMenu.setChoice((locationMenu.getChoice() + 1) % total);
            }
        } else if (key == 13) { // ENTER: directly calculate route and dispatch
            int selectedId = locationMenu.getChoice();
            if (selectedId == emergency.getCurrentLocationId()) {
                statusMessage = "Emergency services are already at this location. Select another.";
            } else {
                emergency.respondToEmergency(selectedId);
            }
        } else if (key == 27) { // ESC: open Settings | ESC ESC: Exit confirmation
            if (waitForSecondEsc()) {
                if (UI::confirmExit()) {
                    showCursor();
                    return 0;
                }
                continue;
            }
            settings.runMenu();
        }
    }
}
