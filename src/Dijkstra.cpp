#include "Dijkstra.h"

#include <algorithm>
#include <limits>
#include <queue>

using namespace std;

ShortestPathResult Dijkstra::findShortestPath(const Graph& graph, int source, int destination) {
    ShortestPathResult result;
    result.reachable = false;
    result.totalTime = -1;

    // Validate vertex IDs before running the algorithm.
    if (!graph.isValidLocation(source) || !graph.isValidLocation(destination)) {
        return result;
    }

    int numVertices = graph.getLocationCount();
    const int INF = numeric_limits<int>::max();

    // dist[v]    = shortest known travel time from source to v.
    // parent[v]  = previous vertex on the best known path to v.
    // visited[v] = true once v's shortest distance is finalized.
    vector<int> dist(numVertices, INF);
    vector<int> parent(numVertices, -1);
    vector<bool> visited(numVertices, false);

    // Min-heap priority queue storing (distance, vertexID).
    // Always picks the unvisited vertex with the smallest tentative distance.
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push(make_pair(0, source));

    while (!pq.empty()) {
        int currentDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Skip outdated entries already finalized with a shorter distance.
        if (visited[u] || currentDist > dist[u]) {
            continue;
        }

        visited[u] = true;

        // Stop early once destination distance is finalized.
        if (u == destination) {
            break;
        }

        // Check all neighboring roads connected to vertex u.
        const vector<Edge>& neighbors = graph.getNeighbors(u);
        for (int i = 0; i < (int)neighbors.size(); i++) {
            int v = neighbors[i].to;
            int weight = neighbors[i].weight;

            // Dijkstra requires non-negative edge weights.
            if (weight < 0 || visited[v]) {
                continue;
            }

            // Avoid integer overflow when adding distances.
            if (dist[u] != INF && dist[u] < INF - weight) {
                int newDist = dist[u] + weight;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                    pq.push(make_pair(newDist, v));
                }
            }
        }
    }

    // If destination is still INF, no route exists.
    if (dist[destination] == INF) {
        return result;
    }

    // Reconstruct path backwards from destination to source using parent[].
    vector<int> path;
    for (int current = destination; current != -1; current = parent[current]) {
        path.push_back(current);
    }
    reverse(path.begin(), path.end());

    // Store each individual road segment's travel time.
    vector<int> segmentTimes;
    for (int i = 0; i + 1 < (int)path.size(); i++) {
        segmentTimes.push_back(graph.getRoadWeight(path[i], path[i + 1]));
    }

    result.reachable = true;
    result.totalTime = dist[destination];
    result.path = path;
    result.segmentTimes = segmentTimes;
    return result;
}
