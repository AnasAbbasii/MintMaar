#include "Settings.h"
#include "FileManager.h"
#include "UI.h"

#include <algorithm>
#include <conio.h>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>
#include <windows.h>

using namespace std;

namespace {

const int DIR_N = 1;
const int DIR_S = 2;
const int DIR_E = 4;
const int DIR_W = 8;

struct Point {
    int x;
    int y;
};

struct Cell {
    int mask;
    string text;
    int color;
    bool isText;
    bool isNode;

    Cell() : mask(0), text(" "), color(3), isText(false), isNode(false) {}
};

string maskToGlyph(int mask) {
    switch (mask) {
        case DIR_E | DIR_W:
        case DIR_E:
        case DIR_W:
            return "─";
        case DIR_N | DIR_S:
        case DIR_N:
        case DIR_S:
            return "│";
        case DIR_S | DIR_E:
            return "┌";
        case DIR_S | DIR_W:
            return "┐";
        case DIR_N | DIR_E:
            return "└";
        case DIR_N | DIR_W:
            return "┘";
        case DIR_N | DIR_S | DIR_E:
            return "├";
        case DIR_N | DIR_S | DIR_W:
            return "┤";
        case DIR_E | DIR_W | DIR_S:
            return "┬";
        case DIR_E | DIR_W | DIR_N:
            return "┴";
        case DIR_N | DIR_S | DIR_E | DIR_W:
            return "┼";
        default:
            return " ";
    }
}

class NetworkCanvas {
private:
    int width;
    int height;
    vector<vector<Cell>> grid;

    bool inBounds(int x, int y) const {
        return x >= 0 && x < width && y >= 0 && y < height;
    }

public:
    NetworkCanvas(int w, int h) : width(w), height(h), grid(h, vector<Cell>(w)) {}

    void drawH(int y, int x1, int x2, int color = 3) {
        if (x1 > x2) swap(x1, x2);
        if (x1 == x2) return;
        for (int x = x1; x <= x2; x++) {
            if (!inBounds(x, y)) continue;
            if (x > x1) grid[y][x].mask |= DIR_W;
            if (x < x2) grid[y][x].mask |= DIR_E;
            if (!grid[y][x].isText && !grid[y][x].isNode) {
                grid[y][x].color = color;
            }
        }
    }

    void drawV(int x, int y1, int y2, int color = 3) {
        if (y1 > y2) swap(y1, y2);
        if (y1 == y2) return;
        for (int y = y1; y <= y2; y++) {
            if (!inBounds(x, y)) continue;
            if (y > y1) grid[y][x].mask |= DIR_N;
            if (y < y2) grid[y][x].mask |= DIR_S;
            if (!grid[y][x].isText && !grid[y][x].isNode) {
                grid[y][x].color = color;
            }
        }
    }

    void drawPath(const vector<Point>& pts, int color = 3) {
        for (size_t i = 0; i + 1 < pts.size(); i++) {
            if (pts[i].y == pts[i + 1].y) {
                drawH(pts[i].y, pts[i].x, pts[i + 1].x, color);
            } else if (pts[i].x == pts[i + 1].x) {
                drawV(pts[i].x, pts[i].y, pts[i + 1].y, color);
            } else {
                // Orthogonal L-bend fallback for non-aligned segments
                drawH(pts[i].y, pts[i].x, pts[i + 1].x, color);
                drawV(pts[i + 1].x, pts[i].y, pts[i + 1].y, color);
            }
        }
    }

    void putLabelCentered(int xCenter, int y, const string& label, int color = 10) {
        int startX = xCenter - (int)label.size() / 2;
        for (int i = 0; i < (int)label.size(); i++) {
            int x = startX + i;
            if (!inBounds(x, y) || grid[y][x].isNode) continue;
            grid[y][x].isText = true;
            grid[y][x].text = string(1, label[i]);
            grid[y][x].color = color;
        }
    }

    void putNodeCentered(int xCenter, int y, const string& code, int color = 11) {
        string box = "[" + code + "]";
        int startX = xCenter - (int)box.size() / 2;
        for (int i = 0; i < (int)box.size(); i++) {
            int x = startX + i;
            if (!inBounds(x, y)) continue;
            grid[y][x].isNode = true;
            grid[y][x].isText = true;
            grid[y][x].text = string(1, box[i]);
            grid[y][x].color = color;
        }
    }

    void render() const {
        for (int y = 0; y < height; y++) {
            // Skip completely blank top/bottom outer padding if empty
            int lastNonEmpty = -1;
            for (int x = width - 1; x >= 0; x--) {
                if (grid[y][x].isText || grid[y][x].isNode || grid[y][x].mask != 0) {
                    lastNonEmpty = x;
                    break;
                }
            }
            if (lastNonEmpty == -1) {
                continue;
            }

            cout << UI::LEFT_MARGIN;
            int currentColor = -1;
            for (int x = 0; x <= lastNonEmpty; x++) {
                const Cell& c = grid[y][x];
                int col = c.color;
                string glyph = c.isText || c.isNode ? c.text : maskToGlyph(c.mask);
                if (glyph == " ") {
                    col = 15;
                }
                if (col != currentColor) {
                    colour(col);
                    currentColor = col;
                }
                cout << glyph;
            }
            colour(15);
            cout << endl;
        }
    }
};

struct EdgeRoute {
    vector<Point> points;
    Point labelPos;
};

pair<string, string> orderedCodePair(const string& a, const string& b) {
    return (a < b) ? make_pair(a, b) : make_pair(b, a);
}

vector<int> findUnreachableLocations(const Graph& graph) {
    int n = graph.getLocationCount();
    vector<int> unreachable;
    if (n <= 1) {
        return unreachable;
    }

    vector<bool> visited(n, false);
    queue<int> q;
    visited[0] = true;
    q.push(0);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        const vector<Edge>& neighbors = graph.getNeighbors(u);
        for (int i = 0; i < (int)neighbors.size(); i++) {
            int v = neighbors[i].to;
            if (v >= 0 && v < n && !visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            unreachable.push_back(i);
        }
    }
    return unreachable;
}

} // namespace

Settings::Settings(Graph& airportGraph) : graph(airportGraph) {}

void Settings::displayRoadNetwork() const {
    UI::header("MINT MAAR");
    UI::sectionHeading("AIRPORT ROAD NETWORK");

    UI::label("Total Locations : ", to_string(graph.getLocationCount()), 11);
    UI::label("Total Roads     : ", to_string(graph.getRoadCount()) + " (bidirectional)", 11);
    cout << endl;

    const vector<Location>& locations = graph.getLocations();
    int n = (int)locations.size();
    if (n == 0) {
        UI::warning("No airport locations exist in the network.");
        UI::pressKey();
        return;
    }

    // Standard 2D airport map grid coordinates keyed by location code.
    map<string, Point> defaultCoords = {
        {"MG", {24, 2}},
        {"PA", {68, 2}},
        {"ES", {6, 8}},
        {"SC", {24, 8}},
        {"T1", {46, 8}},
        {"T2", {68, 8}},
        {"FS", {6, 15}},
        {"CT", {46, 15}},
        {"CA", {68, 15}},
        {"MA", {24, 21}},
        {"RA", {46, 21}}
    };

    // Assign coordinates dynamically for every location in the graph.
    vector<Point> nodePos(n);
    int extraCount = 0;
    int maxRowY = 24;
    for (int i = 0; i < n; i++) {
        auto it = defaultCoords.find(locations[i].code);
        if (it != defaultCoords.end()) {
            nodePos[i] = it->second;
        } else {
            int col = extraCount % 4;
            int row = extraCount / 4;
            nodePos[i] = {6 + col * 20, 28 + row * 4};
            maxRowY = max(maxRowY, nodePos[i].y + 2);
            extraCount++;
        }
    }

    int canvasHeight = max(27, maxRowY + 2);
    int canvasWidth = 78;
    NetworkCanvas canvas(canvasWidth, canvasHeight);

    // Predefined collision-free orthogonal corridors for the default airport roads.
    // Every edge is still queried from the actual adjacency list below (never hardcoded).
    map<pair<string, string>, EdgeRoute> routes;
    auto addRoute = [&](const string& a, const string& b, const vector<Point>& pts, Point lbl) {
        routes[orderedCodePair(a, b)] = {pts, lbl};
    };

    // Straight horizontal roads
    addRoute("MG", "PA", {{24, 2}, {68, 2}}, {46, 2});
    addRoute("ES", "SC", {{6, 8}, {24, 8}}, {15, 8});
    addRoute("SC", "T1", {{24, 8}, {46, 8}}, {35, 8});
    addRoute("T1", "T2", {{46, 8}, {68, 8}}, {57, 8});
    addRoute("CT", "FS", {{6, 15}, {46, 15}}, {26, 15});
    addRoute("MA", "RA", {{24, 21}, {46, 21}}, {35, 21});

    // Straight vertical roads
    addRoute("ES", "FS", {{6, 8}, {6, 15}}, {6, 11});
    addRoute("MG", "SC", {{24, 2}, {24, 8}}, {24, 5});
    addRoute("PA", "T2", {{68, 2}, {68, 8}}, {68, 7});
    addRoute("T1", "CT", {{46, 8}, {46, 15}}, {46, 11});
    addRoute("T2", "CA", {{68, 8}, {68, 15}}, {68, 14});
    addRoute("CT", "RA", {{46, 15}, {46, 21}}, {46, 19});

    // Orthogonal routed roads (planar: zero crossings, zero overlapping labels)
    addRoute("ES", "MG", {{6, 8}, {6, 2}, {24, 2}}, {15, 2});
    addRoute("SC", "PA", {{25, 8}, {25, 4}, {66, 4}, {66, 2}}, {46, 4});
    addRoute("PA", "T1", {{67, 2}, {67, 6}, {47, 6}, {47, 8}}, {57, 6});
    addRoute("T2", "CT", {{66, 8}, {66, 13}, {47, 13}, {47, 15}}, {57, 13});
    addRoute("FS", "MA", {{5, 15}, {5, 21}, {24, 21}}, {14, 21});
    addRoute("FS", "RA", {{7, 15}, {7, 17}, {44, 17}, {44, 21}}, {25, 17});
    addRoute("MA", "CA", {{24, 21}, {24, 24}, {68, 24}, {68, 15}}, {46, 24});
    addRoute("CA", "RA", {{46, 21}, {66, 21}, {66, 15}}, {56, 21});

    // Draw EVERY undirected edge dynamically from the adjacency list (each road once).
    for (int u = 0; u < n; u++) {
        const vector<Edge>& neighbors = graph.getNeighbors(u);
        for (int j = 0; j < (int)neighbors.size(); j++) {
            int v = neighbors[j].to;
            if (u >= v || !graph.isValidLocation(v)) {
                continue;
            }

            pair<string, string> key = orderedCodePair(locations[u].code, locations[v].code);
            auto it = routes.find(key);
            if (it != routes.end()) {
                canvas.drawPath(it->second.points, 15);
            } else {
                // Automatic orthogonal L-bend for any newly added custom road
                Point p1 = nodePos[u];
                Point p2 = nodePos[v];
                canvas.drawPath({p1, {p2.x, p1.y}, p2}, 15);
            }
        }
    }

    // Second pass: draw travel-time labels ON TOP of road lines so labels stay crisp.
    for (int u = 0; u < n; u++) {
        const vector<Edge>& neighbors = graph.getNeighbors(u);
        for (int j = 0; j < (int)neighbors.size(); j++) {
            int v = neighbors[j].to;
            if (u >= v || !graph.isValidLocation(v)) {
                continue;
            }

            string weightLabel = "(" + to_string(neighbors[j].weight) + "m)";
            pair<string, string> key = orderedCodePair(locations[u].code, locations[v].code);
            auto it = routes.find(key);
            if (it != routes.end()) {
                canvas.putLabelCentered(it->second.labelPos.x, it->second.labelPos.y, weightLabel, 11);
            } else {
                Point p1 = nodePos[u];
                Point p2 = nodePos[v];
                int midX = (p1.x + p2.x) / 2;
                canvas.putLabelCentered(midX, p1.y, weightLabel, 11);
            }
        }
    }

    // Third pass: draw location nodes [CODE] ON TOP so codes are always bright and unobstructed.
    for (int i = 0; i < n; i++) {
        canvas.putNodeCentered(nodePos[i].x, nodePos[i].y, locations[i].code, 10);
    }

    canvas.render();
    cout << endl;

    // Report disconnected components explicitly without fabricating roads.
    vector<int> unreachable = findUnreachableLocations(graph);
    if (!unreachable.empty()) {
        string list;
        for (int i = 0; i < (int)unreachable.size(); i++) {
            if (i > 0) list += ", ";
            list += "[" + locations[unreachable[i]].code + "]";
        }
        UI::warning("Disconnected location(s) from [" + locations[0].code + "]: " + list);
        cout << endl;
    }

    // Compact two-column location key below the network.
    UI::thinLine();
    int half = (n + 1) / 2;
    for (int i = 0; i < half; i++) {
        cout << UI::LEFT_MARGIN;
        colour(10);
        cout << "[" << left << setw(2) << locations[i].code << "]" << right;
        colour(15);
        cout << " " << left << setw(30) << locations[i].name << right;

        int j = i + half;
        if (j < n) {
            colour(10);
            cout << "[" << left << setw(2) << locations[j].code << "]" << right;
            colour(15);
            cout << " " << locations[j].name;
        }
        cout << endl;
    }
    colour(15);

    UI::pressKey();
}

void Settings::updateRoadTravelTime() {
    const vector<Location>& locations = graph.getLocations();
    if (locations.empty()) {
        UI::header("MINT MAAR");
        UI::sectionHeading("UPDATE ROAD TRAVEL TIME");
        UI::warning("No airport locations exist in the network.");
        UI::pressKey();
        return;
    }

    // Build location menu dynamically from the existing graph (same style as main screen).
    vector<string> locationNames;
    for (int i = 0; i < (int)locations.size(); i++) {
        locationNames.push_back(locations[i].name);
    }

    Menu locationMenu;
    locationMenu.setItems(locationNames);
    locationMenu.setChoice(0);

    while (true) {
        // Step 1: Select starting location using the exact same Menu UI & navigation.
        locationMenu.render("SELECT LOCATION TO UPDATE", true, "Back to Settings");
        InputEvent locEv = locationMenu.handleKey();
        if (locEv == InputEvent::BACK) {
            return;
        }
        if (locEv != InputEvent::SELECT) {
            continue;
        }

        int startId = locationMenu.getChoice();
        const Location& startLoc = graph.getLocation(startId);
        const vector<Edge>& neighbors = graph.getNeighbors(startId);

        if (neighbors.empty()) {
            UI::header("MINT MAAR");
            UI::sectionHeading("UPDATE ROAD TRAVEL TIME");
            UI::warning(startLoc.name + " has no connected roads to update.");
            UI::pressKey();
            continue;
        }

        // Prepare connected road menu items for key navigation via Menu::handleKey().
        vector<string> roadItems;
        int maxNameLen = 0;
        for (int i = 0; i < (int)neighbors.size(); i++) {
            const Location& nb = graph.getLocation(neighbors[i].to);
            roadItems.push_back(nb.name);
            if ((int)nb.name.size() > maxNameLen) {
                maxNameLen = (int)nb.name.size();
            }
        }

        Menu roadMenu;
        roadMenu.setItems(roadItems);
        roadMenu.setChoice(0);

        // Step 2: Select a connected road to update.
        bool backToLocations = false;
        while (!backToLocations) {
            UI::header("MINT MAAR");
            UI::sectionHeading("UPDATE ROAD TRAVEL TIME");

            colour(8);
            cout << UI::LEFT_MARGIN << "Selected Location: ";
            colour(10);
            cout << startLoc.name << " [" << startLoc.code << "]" << endl << endl;
            colour(15);

            UI::sectionHeading("CONNECTED ROADS");

            int selected = roadMenu.getChoice();
            for (int i = 0; i < (int)neighbors.size(); i++) {
                const Location& nb = graph.getLocation(neighbors[i].to);
                int w = neighbors[i].weight;
                string unit = (w == 1) ? " Minute" : " Minutes";
                int pad = maxNameLen - (int)nb.name.size() + 3;

                cout << UI::LEFT_MARGIN;
                if (i == selected) {
                    colour(112);
                    cout << " [ " << nb.name << " ] ";
                    colour(15);
                } else {
                    colour(15);
                    cout << "[ " << nb.name << " ]";
                    pad += 2; // Align columns cleanly with highlighted row
                }
                for (int p = 0; p < pad; p++) {
                    cout << " ";
                }
                colour(11);
                cout << w << unit << endl;
            }

            cout << endl;
            colour(8);
            cout << UI::LEFT_MARGIN << "Select a road to update." << endl;
            colour(15);
            UI::menuFooter(true, "Back");

            InputEvent roadEv = roadMenu.handleKey();
            if (roadEv == InputEvent::BACK) {
                backToLocations = true;
                continue;
            }
            if (roadEv != InputEvent::SELECT) {
                continue;
            }

            int endId = neighbors[roadMenu.getChoice()].to;
            const Location& endLoc = graph.getLocation(endId);
            int oldWeight = graph.getRoadWeight(startId, endId);

            // Step 3: Prompt for and validate the new travel time.
            UI::header("MINT MAAR");
            UI::sectionHeading("UPDATE ROAD TRAVEL TIME");

            UI::label("Road Selected       : ", startLoc.name + " <-> " + endLoc.name, 11);
            UI::label("Current Travel Time : ", to_string(oldWeight) + ((oldWeight == 1) ? " minute" : " minutes"), 10);
            cout << endl;
            colour(8);
            cout << UI::LEFT_MARGIN << "[ BACKSPACE / ESC ] Cancel" << endl << endl;
            colour(15);

            showCursor();
            bool cancelled = false;
            int newWeight = -1;
            while (true) {
                UI::field("New Travel Time (min)");
                string input = inputField(cancelled);
                if (cancelled) {
                    break;
                }
                if (!parseNonNegativeInt(input, newWeight) || newWeight <= 0) {
                    UI::error("Invalid travel time. Enter a positive whole number of minutes (e.g. 5).");
                    continue;
                }
                break;
            }
            hideCursor();

            if (cancelled) {
                continue;
            }

            cout << endl;

            // Step 4: Update both directions in the undirected graph.
            if (!graph.updateRoadWeight(startId, endId, newWeight)) {
                UI::error("Failed to update road weight in the graph.");
                UI::pressKey();
                return;
            }

            // Step 5: Persist updated network to disk.
            string errMsg;
            if (FileManager::saveNetwork(graph, errMsg)) {
                UI::success("Updated " + startLoc.code + " <-> " + endLoc.code +
                            " from " + to_string(oldWeight) + " min to " +
                            to_string(newWeight) + " min.");
            } else {
                UI::error("Failed to save road update.");
            }

            UI::pressKey();
            return;
        }
    }
}

void Settings::displayAboutScreen() const {
    struct AboutLine {
        string text;
        int color;
    };

    // Organized About content (easy to edit in one place).
    const vector<AboutLine> lines = {
        {"Project:", 11},
        {"MINT MAAR — Airport Emergency Route", 10},
        {"Management System", 10},
        {"", 15},
        {"Academic Details:", 11},
        {"3rd Semester DSA Project", 15},
        {"Class: BSE-25A", 10},
        {"", 15},
        {"GROUP MEMBERS", 11},
        {"", 15},
        {"1. Anas Abbasi           (2504626)", 15},
        {"2. Ali Haider            (2504579)", 15},
        {"3. Hassaan Naveed Abbasi (2504623)", 15},
        {"4. Ayan Gulfaraz         (2504581)", 15},
        {"", 15},
        {"APPLICATION FEATURES", 11},
        {"", 15},
        {"• Dijkstra's Shortest Path Algorithm", 15},
        {"• Airport Road Network Representation", 15},
        {"• Bidirectional Road Connectivity", 15},
        {"• Dynamic Road Travel Time Updates", 15},
        {"• Emergency Location Selection", 15},
        {"• Emergency Vehicle Route Animation", 15},
        {"• Dynamic Animation Based on Road Travel Times", 15},
        {"• Permanent Emergency Services Location Storage", 15},
        {"• Emergency Arrival Notification", 15}
    };

    int scrollOffset = 0;
    while (true) {
        // Reserve rows for header (4), heading (2), and footer (3).
        int windowHeight = 25;
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
            windowHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        }
        int visibleRows = max(5, windowHeight - 10);
        int maxScroll = max(0, (int)lines.size() - visibleRows);
        if (scrollOffset > maxScroll) {
            scrollOffset = maxScroll;
        }

        UI::header("MINT MAAR");
        UI::sectionHeading("ABOUT MINT MAAR");

        int endIndex = min((int)lines.size(), scrollOffset + visibleRows);
        for (int i = scrollOffset; i < endIndex; i++) {
            colour(lines[i].color);
            cout << UI::LEFT_MARGIN << lines[i].text << endl;
        }
        colour(15);

        cout << endl;
        colour(8);
        if (maxScroll > 0) {
            cout << UI::LEFT_MARGIN << "[ ↑ ↓ SCROLL ]" << endl;
        }
        cout << UI::LEFT_MARGIN << "[ ESC ] Back to Settings" << endl;
        colour(15);

        int key = _getch();
        if (key == 27 || key == 8) { // ESC or BACKSPACE returns to Settings
            return;
        } else if (key == 0 || key == 224) {
            int ext = _getch();
            if (ext == 72 && scrollOffset > 0) { // UP arrow
                scrollOffset--;
            } else if (ext == 80 && scrollOffset < maxScroll) { // DOWN arrow
                scrollOffset++;
            }
        }
    }
}

void Settings::runMenu() {
    Menu menu;
    vector<string> items;
    items.push_back("Display Road Network");
    items.push_back("Update Road Travel Time");
    items.push_back("About MINT MAAR");
    menu.setItems(items);
    menu.setChoice(0);

    while (true) {
        menu.render("SETTINGS", true, "Main Menu");
        InputEvent ev = menu.handleKey();
        if (ev == InputEvent::BACK) {
            return;
        }
        if (ev == InputEvent::SELECT) {
            int c = menu.getChoice();
            if (c == 0) {
                displayRoadNetwork();
            } else if (c == 1) {
                updateRoadTravelTime();
            } else if (c == 2) {
                displayAboutScreen();
            }
        }
    }
}
