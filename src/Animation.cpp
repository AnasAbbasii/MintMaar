#include "Animation.h"
#include "UI.h"

#include <chrono>
#include <conio.h>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <windows.h>

using namespace std;

static void clearCurrentLine() {
    cout << "\r" << string(90, ' ') << "\r";
}

// Determine how many visible columns the console can fit on one line.
static int getAvailableLineWidth() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int width = 76;
    if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
        width = (int)(csbi.srWindow.Right - csbi.srWindow.Left) - 4;
    }
    if (width < 40) {
        width = 40;
    }
    return width;
}

void Animation::showArrivalBanner() {
    cout << endl << endl;
    colour(2);
    cout << UI::LEFT_MARGIN << "====================================" << endl;
    colour(10);
    cout << UI::LEFT_MARGIN << "   EMERGENCY SERVICES ARRIVED!" << endl;
    colour(2);
    cout << UI::LEFT_MARGIN << "====================================" << endl;
    colour(15);
}

static int calcRouteWidth(const Graph& graph,
                          const ShortestPathResult& result,
                          const vector<int>& segLens,
                          int startNode,
                          int endNode) {
    int width = 0;
    for (int i = startNode; i <= endNode; i++) {
        width += 2 + (int)graph.getLocation(result.path[i]).code.size(); // [CODE]
        if (i < endNode) {
            width += segLens[i];
        }
    }
    return width;
}

// Draw the entire route (or a single-line viewport if wider than the terminal)
// with road segment lengths proportional to actual travel-time weights.
static void drawSingleLineRoute(const Graph& graph,
                                const ShortestPathResult& result,
                                const vector<int>& segLens,
                                int activeHop,
                                int vehiclePos,
                                bool showVehicle,
                                int maxWidth) {
    int nodeCount = (int)result.path.size();
    int totalHops = nodeCount - 1;

    // If wider than maxWidth, slide a viewport window around the active hop.
    int startNode = 0;
    int endNode = nodeCount - 1;

    if (calcRouteWidth(graph, result, segLens, startNode, endNode) > maxWidth && totalHops > 0) {
        startNode = activeHop;
        endNode = (activeHop + 1 < nodeCount) ? activeHop + 1 : activeHop;
        bool expanded = true;
        while (expanded) {
            expanded = false;
            if (endNode + 1 < nodeCount &&
                calcRouteWidth(graph, result, segLens, startNode, endNode + 1) <= maxWidth) {
                endNode++;
                expanded = true;
            }
            if (startNode - 1 >= 0 &&
                calcRouteWidth(graph, result, segLens, startNode - 1, endNode) <= maxWidth) {
                startNode--;
                expanded = true;
            }
        }
    }

    clearCurrentLine();
    cout << UI::LEFT_MARGIN;

    if (startNode > 0) {
        colour(8);
        cout << "«";
    }

    for (int i = startNode; i <= endNode; i++) {
        const Location& node = graph.getLocation(result.path[i]);

        // Color nodes: green = reached/completed, cyan = active origin, gray = upcoming.
        if (!showVehicle) {
            colour(10);
        } else if (i < activeHop) {
            colour(2);
        } else if (i == activeHop) {
            colour(11);
        } else {
            colour(8);
        }
        cout << "[" << node.code << "]";

        // Draw connecting horizontal road line proportional to edge weight.
        if (i < endNode) {
            int segLen = segLens[i];
            if (showVehicle && i == activeHop) {
                string vehicle = "[E=>]";
                int vLen = (int)vehicle.size();
                if (segLen >= vLen) {
                    colour(8);
                    for (int k = 0; k < vehiclePos; k++) {
                        cout << "─";
                    }
                    colour(12);
                    cout << vehicle;
                    colour(8);
                    for (int k = vehiclePos + vLen; k < segLen; k++) {
                        cout << "─";
                    }
                } else {
                    colour(12);
                    cout << "►";
                    colour(8);
                    for (int k = 1; k < segLen; k++) {
                        cout << "─";
                    }
                }
            } else if (!showVehicle || i < activeHop) {
                colour(2);
                for (int k = 0; k < segLen; k++) {
                    cout << "─";
                }
            } else {
                colour(8);
                for (int k = 0; k < segLen; k++) {
                    cout << "─";
                }
            }
        }
    }

    if (endNode < nodeCount - 1) {
        colour(8);
        cout << "»";
    }

    colour(15);
    cout << flush;
}

bool Animation::playDispatchAnimation(const Graph& graph, const ShortestPathResult& result) {
    if (!result.reachable || result.path.empty()) {
        return false;
    }

    hideCursor();
    UI::sectionHeading("EMERGENCY VEHICLE MOVEMENT");

    int nodeCount = (int)result.path.size();
    int totalHops = nodeCount - 1;
    if (totalHops == 0) {
        vector<int> emptyLens;
        drawSingleLineRoute(graph, result, emptyLens, 0, 0, false, getAvailableLineWidth());
        cout << endl;
        showArrivalBanner();
        return true;
    }

    int maxWidth = getAvailableLineWidth();
    int nodesWidth = 0;
    for (int i = 0; i < nodeCount; i++) {
        nodesWidth += 2 + (int)graph.getLocation(result.path[i]).code.size();
    }

    // Configurable visual scaling: characters per simulated travel minute.
    const int CHARS_PER_MINUTE = 4;
    const int MIN_SEG_LEN = 5; // Minimum length so "[E=>]" fits cleanly

    vector<int> segLens(totalHops, MIN_SEG_LEN);
    int totalRoadWidth = 0;
    for (int hop = 0; hop < totalHops; hop++) {
        int rawLen = result.segmentTimes[hop] * CHARS_PER_MINUTE;
        if (rawLen < MIN_SEG_LEN) {
            rawLen = MIN_SEG_LEN;
        }
        segLens[hop] = rawLen;
        totalRoadWidth += rawLen;
    }

    // If total line exceeds terminal width, scale all road segments proportionally.
    int availableRoadWidth = maxWidth - nodesWidth;
    if (availableRoadWidth > 0 && totalRoadWidth > availableRoadWidth) {
        for (int hop = 0; hop < totalHops; hop++) {
            int scaled = (segLens[hop] * availableRoadWidth) / totalRoadWidth;
            if (scaled < MIN_SEG_LEN) {
                scaled = MIN_SEG_LEN;
            }
            segLens[hop] = scaled;
        }
    }

    // Configurable dynamic timing constants (25% of original playback speed).
    const int MS_PER_MINUTE = 1200;        // 1.2 sec per simulated travel minute
    const int MIN_TOTAL_MS = 1500;         // Practical floor for very short routes
    const int MAX_TOTAL_MS = 20000;        // Practical cap for very long routes
    const int MIN_SEGMENT_MS = 600;        // Minimum duration for a single road segment
    const int INTERMEDIATE_STOP_MS = 260;  // Brief visible stop at each intermediate location

    // Calculate raw duration proportional to each road segment's actual weight.
    vector<int> segmentDurations(totalHops, MIN_SEGMENT_MS);
    int totalDurationMs = 0;
    for (int hop = 0; hop < totalHops; hop++) {
        int rawMs = result.segmentTimes[hop] * MS_PER_MINUTE;
        if (rawMs < MIN_SEGMENT_MS) {
            rawMs = MIN_SEGMENT_MS;
        }
        segmentDurations[hop] = rawMs;
        totalDurationMs += rawMs;
    }

    // Scale proportionally if total duration falls outside practical min/max bounds.
    if (totalDurationMs > 0) {
        if (totalDurationMs < MIN_TOTAL_MS) {
            for (int hop = 0; hop < totalHops; hop++) {
                segmentDurations[hop] = (segmentDurations[hop] * MIN_TOTAL_MS) / totalDurationMs;
            }
        } else if (totalDurationMs > MAX_TOTAL_MS) {
            for (int hop = 0; hop < totalHops; hop++) {
                segmentDurations[hop] = (segmentDurations[hop] * MAX_TOTAL_MS) / totalDurationMs;
            }
        }
    }

    int vLen = 5; // Length of "[E=>]"

    // Move the vehicle progressively along each proportionally-sized road segment.
    for (int hop = 0; hop < totalHops; hop++) {
        int maxPos = (segLens[hop] > vLen) ? (segLens[hop] - vLen) : 0;
        int stepsPerHop = maxPos + 1;
        int stepDelayMs = segmentDurations[hop] / stepsPerHop;
        if (stepDelayMs < 40) {
            stepDelayMs = 40;
        }

        for (int pos = 0; pos <= maxPos; pos++) {
            drawSingleLineRoute(graph, result, segLens, hop, pos, true, maxWidth);

            while (_kbhit()) {
                _getch();
            }

            this_thread::sleep_for(chrono::milliseconds(stepDelayMs));
        }

        // Briefly stop at each intermediate location before continuing.
        if (hop + 1 < totalHops) {
            this_thread::sleep_for(chrono::milliseconds(INTERMEDIATE_STOP_MS));
        }
    }

    // Draw the final arrived state with the full route highlighted green.
    drawSingleLineRoute(graph, result, segLens, totalHops, 0, false, maxWidth);
    cout << endl;

    showArrivalBanner();
    return true;
}
