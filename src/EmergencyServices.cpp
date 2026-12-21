#include "EmergencyServices.h"
#include "Animation.h"
#include "Dijkstra.h"
#include "FileManager.h"
#include "UI.h"

#include <iostream>
#include <string>

using namespace std;

EmergencyServices::EmergencyServices(Graph& airportGraph, int initialLocationId)
    : graph(airportGraph), currentLocationId(initialLocationId) {
    if (!graph.isValidLocation(currentLocationId) && graph.getLocationCount() > 0) {
        currentLocationId = 0;
    }
}

int EmergencyServices::getCurrentLocationId() const {
    return currentLocationId;
}

const Location& EmergencyServices::getCurrentLocation() const {
    return graph.getLocation(currentLocationId);
}

void EmergencyServices::respondToEmergency(int destId) {
    if (!graph.isValidLocation(destId) || destId == currentLocationId) {
        return;
    }

    const Location& sourceLoc = graph.getLocation(currentLocationId);
    const Location& destLoc = graph.getLocation(destId);

    // Run Dijkstra's Shortest Path Algorithm.
    ShortestPathResult result = Dijkstra::findShortestPath(graph, currentLocationId, destId);

    UI::header("MINT MAAR");
    UI::sectionHeading("EMERGENCY ROUTE DISPATCH");

    if (!result.reachable) {
        UI::thinLine();
        cout << endl;
        colour(12);
        cout << UI::LEFT_MARGIN << "No route exists between these locations." << endl;
        colour(15);
        UI::pressKey();
        return;
    }

    // ==================================================
    // SECTION 1: EMERGENCY INFORMATION
    // ==================================================
    UI::thinLine();
    cout << endl;

    colour(8);
    cout << UI::LEFT_MARGIN << "Emergency Services Location:" << endl;
    colour(11);
    cout << UI::LEFT_MARGIN << sourceLoc.name << " [" << sourceLoc.code << "]" << endl << endl;

    colour(8);
    cout << UI::LEFT_MARGIN << "Emergency Location:" << endl;
    colour(10);
    cout << UI::LEFT_MARGIN << destLoc.name << " [" << destLoc.code << "]" << endl << endl;

    colour(8);
    cout << UI::LEFT_MARGIN << "Total Estimated Time:" << endl;
    colour(10);
    string timeUnit = (result.totalTime == 1) ? " Minute" : " Minutes";
    cout << UI::LEFT_MARGIN << result.totalTime << timeUnit << endl << endl;

    UI::thinLine();
    cout << endl;

    // ==================================================
    // SECTION 2: SHORTEST ROUTE
    // ==================================================
    UI::sectionHeading("SHORTEST ROUTE");

    cout << UI::LEFT_MARGIN;
    for (int i = 0; i < (int)result.path.size(); i++) {
        const Location& node = graph.getLocation(result.path[i]);
        if (i == 0) {
            colour(11);
        } else if (i + 1 == (int)result.path.size()) {
            colour(10);
        } else {
            colour(15);
        }
        cout << node.name << " [" << node.code << "]";
        if (i + 1 < (int)result.path.size()) {
            colour(3);
            cout << " → ";
        }
    }
    cout << endl << endl;
    colour(15);

    UI::thinLine();
    cout << endl;

    // ==================================================
    // SECTION 3: EMERGENCY VEHICLE ANIMATION
    // ==================================================
    bool arrived = Animation::playDispatchAnimation(graph, result);

    // Silently update and persist the new emergency services location after arrival.
    if (arrived) {
        currentLocationId = destId;
        string errMsg;
        FileManager::saveEmergencyLocation(currentLocationId, errMsg);
    }

    UI::pressKey();
}
