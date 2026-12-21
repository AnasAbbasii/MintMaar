#pragma once

#include "Graph.h"
#include <vector>

// Holds the result of running Dijkstra's shortest-path algorithm.
struct ShortestPathResult {
    bool reachable;                // True if a valid path exists from source to destination
    int totalTime;                 // Minimum total travel time in minutes
    std::vector<int> path;         // Ordered vertex IDs from source to destination
    std::vector<int> segmentTimes; // Travel time for each road segment (size == path.size() - 1)
};

// Implements Dijkstra's Shortest Path Algorithm using a min-heap priority queue.
class Dijkstra {
public:
    // Calculate the minimum-travel-time route between source and destination.
    // Time Complexity : O((V + E) log V) using adjacency list + binary heap priority_queue.
    // Space Complexity: O(V) for distance, parent, visited arrays, and priority queue.
    static ShortestPathResult findShortestPath(const Graph& graph, int source, int destination);
};
