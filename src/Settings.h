#pragma once

#include "Graph.h"

// Handles the Settings menu: viewing the airport road network and updating road travel times.
class Settings {
private:
    Graph& graph;

    // Display the dynamic 2D connected airport road network with live travel times.
    void displayRoadNetwork() const;

    // Allow the user to update an existing undirected road's travel time and persist to disk.
    void updateRoadTravelTime();

    // Display project information, academic details, group members, and features.
    void displayAboutScreen() const;

public:
    explicit Settings(Graph& airportGraph);

    // Run the Settings submenu loop.
    void runMenu();
};
