#include "FileManager.h"

#include <direct.h>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

const string FileManager::DATA_DIR = "data";
const string FileManager::NETWORK_FILE = "data/airport_network.txt";
const string FileManager::LOCATION_FILE = "data/emergency_location.txt";

// Simple struct used while saving undirected roads to a file.
struct RoadRecord {
    int from;
    int to;
    int weight;
};

bool FileManager::ensureDataDir() {
    // _mkdir returns 0 if created, or -1 if it already exists.
    _mkdir(DATA_DIR.c_str());
    return true;
}

string FileManager::getNetworkFilePath() {
    return NETWORK_FILE;
}

string FileManager::getLocationFilePath() {
    return LOCATION_FILE;
}

// Read the next non-empty, non-comment line from a file.
static bool nextDataLine(ifstream& file, string& line) {
    while (getline(file, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.pop_back();
        }
        int firstChar = -1;
        for (int i = 0; i < (int)line.size(); i++) {
            if (line[i] != ' ' && line[i] != '\t') {
                firstChar = i;
                break;
            }
        }
        if (firstChar == -1 || line[firstChar] == '#') {
            continue;
        }
        line = line.substr(firstChar);
        return true;
    }
    return false;
}

bool FileManager::loadNetwork(Graph& graph, string& errorMessage) {
    errorMessage = "";
    ifstream file(NETWORK_FILE);
    if (!file.is_open()) {
        errorMessage = "Network file not found. Using default airport network.";
        return false;
    }

    Graph tempGraph;
    string line;

    // 1. Read LOCATIONS <count>
    if (!nextDataLine(file, line)) {
        errorMessage = "Network file is empty or corrupted. Using default airport network.";
        return false;
    }

    istringstream locHeader(line);
    string keyword;
    int locationCount = 0;
    if (!(locHeader >> keyword >> locationCount) || keyword != "LOCATIONS" || locationCount <= 0) {
        errorMessage = "Invalid LOCATIONS header in network file. Using default network.";
        return false;
    }

    // 2. Read each location line: id|code|name
    for (int i = 0; i < locationCount; i++) {
        if (!nextDataLine(file, line)) {
            errorMessage = "Unexpected end of file while reading locations. Using default network.";
            return false;
        }
        istringstream ss(line);
        string idStr, code, name;
        if (!getline(ss, idStr, '|') ||
            !getline(ss, code, '|') ||
            !getline(ss, name)) {
            errorMessage = "Corrupted location entry in network file. Using default network.";
            return false;
        }
        int id = -1;
        try {
            id = stoi(idStr);
        } catch (...) {
            errorMessage = "Invalid location ID in network file. Using default network.";
            return false;
        }
        if (id != i || code.empty() || name.empty()) {
            errorMessage = "Mismatched location data in network file. Using default network.";
            return false;
        }
        tempGraph.addLocation(code, name);
    }

    // 3. Read ROADS <count>
    if (!nextDataLine(file, line)) {
        errorMessage = "Missing ROADS section in network file. Using default network.";
        return false;
    }
    istringstream roadHeader(line);
    int roadCount = 0;
    if (!(roadHeader >> keyword >> roadCount) || keyword != "ROADS" || roadCount < 0) {
        errorMessage = "Invalid ROADS header in network file. Using default network.";
        return false;
    }

    // 4. Read each undirected road line: from|to|weight
    for (int i = 0; i < roadCount; i++) {
        if (!nextDataLine(file, line)) {
            errorMessage = "Unexpected end of file while reading roads. Using default network.";
            return false;
        }
        istringstream ss(line);
        string uStr, vStr, wStr;
        if (!getline(ss, uStr, '|') ||
            !getline(ss, vStr, '|') ||
            !getline(ss, wStr)) {
            errorMessage = "Corrupted road entry in network file. Using default network.";
            return false;
        }
        int u = -1, v = -1, weight = -1;
        try {
            u = stoi(uStr);
            v = stoi(vStr);
            weight = stoi(wStr);
        } catch (...) {
            errorMessage = "Invalid numeric value in road entry. Using default network.";
            return false;
        }
        if (!tempGraph.addRoad(u, v, weight)) {
            errorMessage = "Invalid or duplicate road entry in network file. Using default network.";
            return false;
        }
    }

    graph = tempGraph;
    return true;
}

bool FileManager::saveNetwork(const Graph& graph, string& errorMessage) {
    errorMessage = "";
    ensureDataDir();

    ofstream file(NETWORK_FILE, ios::trunc);
    if (!file.is_open()) {
        errorMessage = "Cannot write to " + NETWORK_FILE;
        return false;
    }

    file << "# MINT MAAR Airport Road Network\n";
    file << "# Format: LOCATIONS <count>, then id|code|name\n";
    file << "LOCATIONS " << graph.getLocationCount() << "\n";

    const vector<Location>& locations = graph.getLocations();
    for (int i = 0; i < (int)locations.size(); i++) {
        file << locations[i].id << "|" << locations[i].code << "|" << locations[i].name << "\n";
    }

    // Collect each undirected road only once (when from < to).
    vector<RoadRecord> roads;
    for (int u = 0; u < graph.getLocationCount(); u++) {
        const vector<Edge>& neighbors = graph.getNeighbors(u);
        for (int i = 0; i < (int)neighbors.size(); i++) {
            int v = neighbors[i].to;
            if (u < v) {
                RoadRecord r = {u, v, neighbors[i].weight};
                roads.push_back(r);
            }
        }
    }

    file << "\n# Format: ROADS <count>, then fromID|toID|travelTimeMinutes\n";
    file << "ROADS " << roads.size() << "\n";
    for (int i = 0; i < (int)roads.size(); i++) {
        file << roads[i].from << "|" << roads[i].to << "|" << roads[i].weight << "\n";
    }

    if (file.fail()) {
        errorMessage = "Error while writing network data.";
        return false;
    }
    return true;
}

bool FileManager::loadEmergencyLocation(const Graph& graph, int& locationId, string& errorMessage) {
    errorMessage = "";
    ifstream file(LOCATION_FILE);
    if (!file.is_open()) {
        errorMessage = "Saved emergency location not found. Defaulting to Emergency Services Station.";
        return false;
    }

    string line;
    if (!nextDataLine(file, line)) {
        errorMessage = "Saved emergency location file is empty. Using default starting location.";
        return false;
    }

    int parsedId = -1;
    try {
        size_t pos = 0;
        parsedId = stoi(line, &pos);
        if (pos != line.size()) {
            errorMessage = "Saved emergency location file is corrupted. Using default starting location.";
            return false;
        }
    } catch (...) {
        errorMessage = "Saved emergency location file is corrupted. Using default starting location.";
        return false;
    }

    if (!graph.isValidLocation(parsedId)) {
        errorMessage = "Saved location ID is out of range. Using default starting location.";
        return false;
    }

    locationId = parsedId;
    return true;
}

bool FileManager::saveEmergencyLocation(int locationId, string& errorMessage) {
    errorMessage = "";
    ensureDataDir();

    ofstream file(LOCATION_FILE, ios::trunc);
    if (!file.is_open()) {
        errorMessage = "Cannot write to " + LOCATION_FILE;
        return false;
    }

    file << "# MINT MAAR Last Saved Emergency Services Location (Vertex ID)\n";
    file << locationId << "\n";

    if (file.fail()) {
        errorMessage = "Error while writing emergency location.";
        return false;
    }
    return true;
}
