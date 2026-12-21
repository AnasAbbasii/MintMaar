#pragma once

#include "Graph.h"

// Manages emergency services' current (persistent) location and handles the
// end-to-end emergency response workflow: input -> Dijkstra -> display -> animate -> save.
class EmergencyServices {
private:
    Graph& graph;
    int currentLocationId;

public:
    EmergencyServices(Graph& airportGraph, int initialLocationId);

    // Retrieve current vertex ID of the emergency services unit.
    int getCurrentLocationId() const;

    // Retrieve current location metadata.
    const Location& getCurrentLocation() const;

    // Run Dijkstra for the selected destination, display minimal dispatch info,
    // play the vehicle movement animation, and silently persist the new location.
    void respondToEmergency(int destId);
};
