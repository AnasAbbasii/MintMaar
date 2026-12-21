#pragma once

#include <string>
#include <vector>

// Represents a single airport location (vertex in the graph).
struct Location {
    int id;
    std::string code;
    std::string name;
};

// Represents a directed adjacency-list edge (road segment).
// Since the airport road network is undirected, each road is stored in both endpoints' lists.
struct Edge {
    int to;
    int weight; // Estimated travel time in minutes (non-negative)
};

// Weighted undirected graph representing the airport road network using an adjacency list.
class Graph {
private:
    std::vector<Location> locations;
    std::vector<std::vector<Edge>> adjList;

    // Helper: lowercase copy for case-insensitive lookup.
    static std::string toLower(const std::string& text);
    // Helper: trim leading and trailing whitespace.
    static std::string trim(const std::string& text);

public:
    Graph();

    // Remove all locations and roads.
    void clear();

    // Add a new location (vertex) and return its assigned ID.
    int addLocation(const std::string& code, const std::string& name);

    // Add an undirected road between vertex u and vertex v with given travel time.
    // Returns false if vertices are invalid, u == v, weight < 0, or road already exists.
    bool addRoad(int u, int v, int weight);

    // Update travel time of an existing undirected road in BOTH directions.
    // Returns false if vertices are invalid, weight < 0, or road does not exist.
    bool updateRoadWeight(int u, int v, int newWeight);

    // Check if a vertex ID is valid.
    bool isValidLocation(int id) const;

    // Check if a direct road exists between u and v.
    bool hasRoad(int u, int v) const;

    // Retrieve current travel time between u and v, or -1 if no direct road exists.
    int getRoadWeight(int u, int v) const;

    // Return number of locations (vertices).
    int getLocationCount() const;

    // Return total number of undirected roads (edges).
    int getRoadCount() const;

    // Retrieve location metadata by ID.
    const Location& getLocation(int id) const;

    // Return all locations.
    const std::vector<Location>& getLocations() const;

    // Return all outgoing edges (neighbors) of a given vertex.
    const std::vector<Edge>& getNeighbors(int id) const;

    // Resolve user input (numeric ID, short code, or full location name) to a vertex ID.
    // Returns -1 if no matching location exists.
    int findLocationByInput(const std::string& input) const;

    // Populate the graph with the default 11-location MINT MAAR airport road network.
    void loadDefaultNetwork();
};
