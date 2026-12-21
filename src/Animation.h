#pragma once

#include "Dijkstra.h"
#include "Graph.h"

// Handles supplementary console visualization of the emergency vehicle travelling
// along the already-calculated shortest route.
class Animation {
public:
    // Animate the emergency vehicle moving step-by-step along result.path.
    // Displays the arrival banner once all hops are completed.
    // Returns true if animation completed successfully.
    static bool playDispatchAnimation(const Graph& graph, const ShortestPathResult& result);

    // Display the standard arrival banner.
    static void showArrivalBanner();
};
