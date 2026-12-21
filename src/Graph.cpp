#include "Graph.h"

#include <stdexcept>

using namespace std;

Graph::Graph() {}

string Graph::toLower(const string& text) {
    string out = text;
    for (int i = 0; i < (int)out.size(); i++) {
        if (out[i] >= 'A' && out[i] <= 'Z') {
            out[i] = out[i] + 32;
        }
    }
    return out;
}

string Graph::trim(const string& text) {
    int start = 0;
    while (start < (int)text.size() && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r')) {
        start++;
    }
    int end = (int)text.size();
    while (end > start && (text[end - 1] == ' ' || text[end - 1] == '\t' || text[end - 1] == '\r')) {
        end--;
    }
    return text.substr(start, end - start);
}

void Graph::clear() {
    locations.clear();
    adjList.clear();
}

int Graph::addLocation(const string& code, const string& name) {
    int id = (int)locations.size();
    Location loc;
    loc.id = id;
    loc.code = code;
    loc.name = name;
    locations.push_back(loc);
    adjList.push_back(vector<Edge>());
    return id;
}

bool Graph::isValidLocation(int id) const {
    return id >= 0 && id < (int)locations.size();
}

bool Graph::hasRoad(int u, int v) const {
    if (!isValidLocation(u) || !isValidLocation(v)) {
        return false;
    }
    for (int i = 0; i < (int)adjList[u].size(); i++) {
        if (adjList[u][i].to == v) {
            return true;
        }
    }
    return false;
}

int Graph::getRoadWeight(int u, int v) const {
    if (!isValidLocation(u) || !isValidLocation(v)) {
        return -1;
    }
    for (int i = 0; i < (int)adjList[u].size(); i++) {
        if (adjList[u][i].to == v) {
            return adjList[u][i].weight;
        }
    }
    return -1;
}

bool Graph::addRoad(int u, int v, int weight) {
    if (!isValidLocation(u) || !isValidLocation(v) || u == v || weight < 0) {
        return false;
    }
    if (hasRoad(u, v)) {
        return false;
    }

    // Undirected graph: add the road in both directions.
    Edge e1 = {v, weight};
    Edge e2 = {u, weight};
    adjList[u].push_back(e1);
    adjList[v].push_back(e2);
    return true;
}

bool Graph::updateRoadWeight(int u, int v, int newWeight) {
    if (!isValidLocation(u) || !isValidLocation(v) || u == v || newWeight < 0) {
        return false;
    }

    bool updatedUV = false;
    bool updatedVU = false;

    // Update u -> v
    for (int i = 0; i < (int)adjList[u].size(); i++) {
        if (adjList[u][i].to == v) {
            adjList[u][i].weight = newWeight;
            updatedUV = true;
            break;
        }
    }

    // Update v -> u
    for (int i = 0; i < (int)adjList[v].size(); i++) {
        if (adjList[v][i].to == u) {
            adjList[v][i].weight = newWeight;
            updatedVU = true;
            break;
        }
    }

    return updatedUV && updatedVU;
}

int Graph::getLocationCount() const {
    return (int)locations.size();
}

int Graph::getRoadCount() const {
    int totalDirectedEdges = 0;
    for (int i = 0; i < (int)adjList.size(); i++) {
        totalDirectedEdges += (int)adjList[i].size();
    }
    return totalDirectedEdges / 2;
}

const Location& Graph::getLocation(int id) const {
    if (!isValidLocation(id)) {
        throw out_of_range("Invalid airport location ID: " + to_string(id));
    }
    return locations[id];
}

const vector<Location>& Graph::getLocations() const {
    return locations;
}

const vector<Edge>& Graph::getNeighbors(int id) const {
    if (!isValidLocation(id)) {
        throw out_of_range("Invalid airport location ID: " + to_string(id));
    }
    return adjList[id];
}

int Graph::findLocationByInput(const string& input) const {
    string cleaned = trim(input);
    if (cleaned.empty()) {
        return -1;
    }

    // 1. Check if input is a numeric ID.
    bool allDigits = true;
    for (int i = 0; i < (int)cleaned.size(); i++) {
        if (cleaned[i] < '0' || cleaned[i] > '9') {
            allDigits = false;
            break;
        }
    }
    if (allDigits) {
        try {
            int id = stoi(cleaned);
            if (isValidLocation(id)) {
                return id;
            }
        } catch (...) {
            return -1;
        }
        return -1;
    }

    // 2. Match by short code or full name (case-insensitive).
    string lowerInput = toLower(cleaned);
    for (int i = 0; i < (int)locations.size(); i++) {
        if (toLower(locations[i].code) == lowerInput ||
            toLower(locations[i].name) == lowerInput) {
            return locations[i].id;
        }
    }

    return -1;
}

void Graph::loadDefaultNetwork() {
    clear();

    // 11 predefined airport locations (vertex 0 is the default starting station).
    int es = addLocation("ES", "Emergency Services Station");
    int mg = addLocation("MG", "Main Gate");
    int sc = addLocation("SC", "Security Checkpoint");
    int pa = addLocation("PA", "Parking Area");
    int t1 = addLocation("T1", "Terminal 1");
    int t2 = addLocation("T2", "Terminal 2");
    int ct = addLocation("CT", "Control Tower");
    int fs = addLocation("FS", "Fire Station");
    int ma = addLocation("MA", "Maintenance Area");
    int ca = addLocation("CA", "Cargo Area");
    int ra = addLocation("RA", "Runway Access");

    // 20 bidirectional roads with estimated travel times in minutes.
    addRoad(es, mg, 3);
    addRoad(es, sc, 2);
    addRoad(es, fs, 2);

    addRoad(mg, sc, 2);
    addRoad(mg, pa, 3);

    addRoad(sc, pa, 2);
    addRoad(sc, t1, 4);

    addRoad(pa, t1, 3);
    addRoad(pa, t2, 5);

    addRoad(t1, t2, 2);
    addRoad(t1, ct, 4);

    addRoad(t2, ct, 3);
    addRoad(t2, ca, 6);

    addRoad(ct, fs, 5);
    addRoad(ct, ra, 4);

    addRoad(fs, ma, 3);
    addRoad(fs, ra, 4);

    addRoad(ma, ca, 2);
    addRoad(ma, ra, 3);

    addRoad(ca, ra, 5);
}
