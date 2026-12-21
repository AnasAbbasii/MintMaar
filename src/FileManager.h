#pragma once

#include "Graph.h"
#include <string>

// Handles persistent storage for the airport road network and emergency services location.
class FileManager {
private:
    static const std::string DATA_DIR;
    static const std::string NETWORK_FILE;
    static const std::string LOCATION_FILE;

    // Ensure the data directory exists before writing files.
    static bool ensureDataDir();

public:
    static std::string getNetworkFilePath();
    static std::string getLocationFilePath();

    // Load the airport road network from disk into graph.
    // Returns true if loaded cleanly, false if missing/empty/corrupted.
    static bool loadNetwork(Graph& graph, std::string& errorMessage);

    // Save the airport road network to disk.
    static bool saveNetwork(const Graph& graph, std::string& errorMessage);

    // Load the last saved emergency services location ID.
    // Validates the ID against graph. Returns true on success.
    static bool loadEmergencyLocation(const Graph& graph, int& locationId, std::string& errorMessage);

    // Save the current emergency services location ID permanently to disk.
    static bool saveEmergencyLocation(int locationId, std::string& errorMessage);
};
