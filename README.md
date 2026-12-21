# MINT MAAR

> **Airport Emergency Route Management System**  
> A C++17 terminal application that finds the fastest emergency response route across an airport road network using **Dijkstra's Shortest Path Algorithm**, a **min-heap priority queue**, and an **adjacency list**, paired with a dynamic 2D network map and proportional vehicle dispatch animation.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus)
![Platform](https://img.shields.io/badge/Platform-Windows%20Console-0078D6?style=flat-square&logo=windows)
![Course](https://img.shields.io/badge/Course-3rd%20Semester%20DSA-2E8B57?style=flat-square)
![Class](https://img.shields.io/badge/Class-BSE--25A-17A2B8?style=flat-square)

---

## Table of Contents

- [Project Introduction](#project-introduction)
- [Project Overview](#project-overview)
- [Features](#features)
- [Data Structures and Algorithms](#data-structures-and-algorithms)
- [Project Structure](#project-structure)
- [How the Application Works](#how-the-application-works)
- [User Interface and Controls](#user-interface-and-controls)
- [Installation and Execution](#installation-and-execution)
- [Project Team](#project-team)
- [Technologies Used](#technologies-used)
- [Future Improvements](#future-improvements)

---

## Project Introduction

**MINT MAAR** is a **3rd Semester Data Structures and Algorithms (DSA)** project developed by **BSE-25A**.

It models an airport road network as a weighted, undirected graph and helps emergency services quickly determine and visualize the minimum-travel-time route from their current station to any emergency location inside the airport.

---

## Project Overview

During an airport emergency, every minute matters. Choosing a suboptimal road between terminals, cargo areas, or runway access points can delay response teams unnecessarily.

MINT MAAR solves this problem through a lightweight, interactive Windows console system:

- **Airport Road Network:** 11 interconnected airport locations linked by 20 bidirectional roads, each weighted by estimated travel time in minutes.
- **Fastest Route Selection:** When an operator selects an emergency destination from the main menu, the system runs Dijkstra's algorithm from the emergency unit's current saved location.
- **Visual Dispatch:** The shortest route and total estimated travel time are displayed immediately, followed by a console vehicle animation (`[E=>]`) scaled to each road segment's actual travel time.
- **Persistent Unit Tracking:** Once the unit arrives at the emergency location, that vertex ID is saved permanently to disk so subsequent dispatches automatically begin from the updated location.
- **Live Road Maintenance:** Users can inspect the full network as a colour-coded 2D map and update road travel times in Settings; updates are applied bidirectionally and saved to disk.

---

## Features

All features below are implemented in the current codebase:

- **Interactive Terminal UI:** Arrow-key driven menus with inverse highlight bars, UTF-8 box-drawing borders, colour-coded status messages, and dark background styling.
- **Graph-Based Airport Network:** Models locations as vertices (`Location`) and roads as adjacency-list edges (`Edge`) with `id`, `code`, `name`, and non-negative `weight`.
- **Bidirectional Road Connectivity:** Every road is stored in both endpoints' adjacency lists, representing two-way airport traffic.
- **Dijkstra's Shortest Path Algorithm:** Uses a binary min-heap `std::priority_queue` with early termination once the destination vertex is finalized.
- **Shortest Route Reconstruction:** Rebuilds the full vertex sequence using a `parent[]` array and records per-segment travel times.
- **Estimated Travel Time Display:** Shows minimum total travel time in minutes alongside the full ordered route (`Name [CODE] → ...`).
- **Emergency Vehicle Movement Animation:** Renders `[E=>]` travelling along a single-line viewport with completed segments highlighted in green and upcoming segments in gray.
- **Dynamic Animation Timing & Road Lengths:** Segment character lengths (`4 chars/min`, minimum `5`) and playback durations (`1200 ms/min`, bounded between `1500 ms` and `20000 ms` total) scale proportionally to each road's weight.
- **Permanent Location & Network Storage:** Automatically loads and saves both the airport road network (`data/airport_network.txt`) and the unit's last location (`data/emergency_location.txt`). Missing or corrupted files fall back cleanly to defaults.
- **2D Connected Airport Road Network Visualization:** Draws all locations and bidirectional roads dynamically from the adjacency list on a UTF-8 orthogonal grid—**green** `[CODE]` nodes, **white** road lines, and **cyan** `(Xm)` travel-time labels—with zero crossings for the default network.
- **Connectivity Verification:** Runs a BFS check from vertex `0` when displaying the 2D network and prints a warning if any location becomes unreachable rather than fabricating roads.
- **Dynamic Road Travel Time Updates:** Allows selecting a location and one of its connected roads using the same arrow-key menu style as the main screen, validates positive integer inputs, updates both directions, and persists changes to disk.
- **Same-Location Detection:** Prevents dispatching to the location where emergency services are already stationed and displays a clear warning message.
- **Emergency Arrival Notification:** Prints an arrival banner once the dispatch animation finishes and saves the new station location silently.
- **Settings Menu & About Screen:** Clean Settings menu (`Display Road Network`, `Update Road Travel Time`, `About MINT MAAR`) with an About screen that supports `↑`/`↓` scrolling when console height is limited.
- **Exit Confirmation:** Double-pressing `ESC` from the main screen opens a `YES` / `NO` shutdown confirmation dialog (defaulting to `NO`).

---

## Data Structures and Algorithms

| Concept | Implementation | Why It Is Used |
|---|---|---|
| **Graph** | `Graph` class (`src/Graph.h`, `src/Graph.cpp`) storing `locations` and `adjList` | Naturally models airport locations as vertices and roads as edges. |
| **Adjacency List** | `std::vector<std::vector<Edge>> adjList` | Space-efficient (`O(V + E)`) for sparse road networks and fast when iterating over a vertex's connected roads. |
| **Weighted Bidirectional Edges** | `Edge { int to; int weight; }` inserted into both `adjList[u]` and `adjList[v]` | Represents two-way airport roads with non-negative travel times in minutes. |
| **Dijkstra's Algorithm** | `Dijkstra::findShortestPath()` (`src/Dijkstra.cpp`) | Guarantees the minimum-travel-time route for graphs with non-negative edge weights in `O((V + E) log V)` time. |
| **Min-Heap Priority Queue** | `std::priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>>` | Efficiently selects the unvisited vertex with the smallest tentative distance in `O(log V)` per push/pop. |
| **Path Reconstruction** | `std::vector<int> parent(numVertices, -1)` reversed from destination to source | Recovers the exact ordered sequence of airport locations and segment weights on the shortest route. |
| **Breadth-First Search (BFS)** | `findUnreachableLocations()` in `src/Settings.cpp` | Verifies whether all locations belong to one connected component before displaying the 2D map. |
| **File Handling** | `FileManager` (`src/FileManager.h`, `src/FileManager.cpp`) using `std::ifstream` / `std::ofstream` | Persists road weights and emergency unit location across application restarts. |

### Complexity Summary

- **Graph Storage (Adjacency List):** `O(V + E)` space
- **Shortest Path (Dijkstra + Min-Heap):** `O((V + E) log V)` time, `O(V)` auxiliary space
- **Connectivity Check (BFS):** `O(V + E)` time, `O(V)` space

---

## Project Structure

```text
MINT-MAAR/
│
├── src/
│   ├── main.cpp                 # Entry point, data loading, main menu & double-ESC exit loop
│   ├── Graph.h / Graph.cpp      # Weighted undirected graph (adjacency list) & default 11-node network
│   ├── Dijkstra.h / .cpp        # Min-heap Dijkstra shortest-path algorithm & path reconstruction
│   ├── EmergencyServices.h/.cpp # Current unit tracking & dispatch workflow
│   ├── Animation.h / .cpp       # Proportional single-line vehicle animation & arrival banner
│   ├── FileManager.h / .cpp     # Load/save persistence for network & emergency location files
│   ├── Settings.h / .cpp        # 2D network canvas, road weight editor & scrollable About screen
│   ├── UI.h / UI.cpp            # Console colours, UTF-8 box drawing, input helpers & Menu class
│   └── chato.cpp                # Original UI design reference (not compiled into executable)
│
├── data/
│   ├── airport_network.txt      # Saved locations and bidirectional road travel times
│   └── emergency_location.txt   # Saved vertex ID of emergency services' current location
│
├── DSA PBL Spring 26.pdf        # Course project brief
├── mint_maar.exe                # Compiled Windows executable
├── README.md                    # Project documentation
└── .gitignore
```

### Default Airport Locations

| ID | Code | Location |
|---|---|---|
| 0 | `ES` | Emergency Services Station |
| 1 | `MG` | Main Gate |
| 2 | `SC` | Security Checkpoint |
| 3 | `PA` | Parking Area |
| 4 | `T1` | Terminal 1 |
| 5 | `T2` | Terminal 2 |
| 6 | `CT` | Control Tower |
| 7 | `FS` | Fire Station |
| 8 | `MA` | Maintenance Area |
| 9 | `CA` | Cargo Area |
| 10 | `RA` | Runway Access |

---

## How the Application Works

1. **Startup:** `main()` enables UTF-8 console output, hides the cursor, loads `data/airport_network.txt` and `data/emergency_location.txt` (creating defaults if missing or invalid), and builds the location menu dynamically from the graph.
2. **Location Selection:** The user navigates the list of airport locations using `↑` / `↓` arrows and presses `ENTER` to select an emergency destination.
3. **Same-Location Check:** If the selected destination matches the emergency unit's current location, the system displays a warning (`Emergency services are already at this location. Select another.`).
4. **Shortest Path Calculation:** Otherwise, `Dijkstra::findShortestPath()` calculates the minimum-travel-time route from the unit's current location to the destination.
5. **Dispatch Summary:** The Emergency Route Dispatch screen displays the current location, target location, total estimated travel time, and the full shortest route.
6. **Vehicle Animation:** `Animation::playDispatchAnimation()` animates `[E=>]` moving across each proportionally sized and timed road segment along the route.
7. **Arrival Notification:** An `EMERGENCY SERVICES ARRIVED!` banner appears when the unit reaches the destination.
8. **Persistent Update:** `FileManager::saveEmergencyLocation()` silently updates `data/emergency_location.txt` with the new vertex ID so the next dispatch starts from the arrived location.

### Accessing Settings & Updating Road Times

1. Press `ESC` once on the main screen to open **Settings**.
2. Choose **Display Road Network** to inspect the colour-coded 2D map, or **Update Road Travel Time** to select a location and connected road via arrow keys, enter a positive integer travel time (minutes), update both directions, and save to `data/airport_network.txt`.
3. Choose **About MINT MAAR** to view project details, team members, and features.
4. Press `ESC` to return from Settings to the main menu.

---

## User Interface and Controls

### Screens

| Screen | Purpose |
|---|---|
| **Main Location Selection Menu** | Displays the current emergency unit location and a dynamic arrow-key list of all airport destinations. |
| **Emergency Route Dispatch** | Shows source, destination, total estimated travel time, shortest route chain, live vehicle animation, and arrival banner. |
| **2D Airport Road Network** | Dynamic UTF-8 map with **green** `[CODE]` nodes, **white** road lines, **cyan** `(Xm)` travel times, connectivity warning if disconnected, and a two-column location key. |
| **Settings Menu** | Provides access to `Display Road Network`, `Update Road Travel Time`, and `About MINT MAAR`. |
| **Update Road Travel Time** | Reuses the main menu selection style for choosing a location, lists its connected roads with aligned travel times, validates positive whole-minute inputs, and saves changes. |
| **About MINT MAAR** | Displays project overview, academic details, group members, and features with optional scrolling when terminal height is small. |
| **Exit Confirmation** | `YES` / `NO` confirmation box triggered by pressing `ESC` twice consecutively from the main menu. |

### Keyboard Controls

| Key | Main Menu | Settings / Submenus | About Screen | Input Field |
|---|---|---|---|---|
| `↑` / `↓` | Move selection (wraparound) | Move selection (wraparound) | Scroll (when content exceeds screen) | Ignored |
| `ENTER` | Dispatch to selected location | Select highlighted option | — | Submit value |
| `1` – `9` | — | Quick-select option (via `Menu::handleKey`) | — | Type digit |
| `ESC` | Open Settings | Go back to previous menu | Back to Settings | Cancel input |
| `ESC ESC` | Open exit confirmation | — | — | — |
| `BACKSPACE` | — | Go back (via `Menu::handleKey`) | Back to Settings | Delete char / cancel when empty |

---

## Installation and Execution

### Prerequisites

- **OS:** Windows (uses `<windows.h>`, `<conio.h>`, and `<direct.h>`)
- **Compiler:** MinGW / MSYS2 `g++` with C++17 support

### Build & Run

1. Clone or download the repository and open the project folder in a terminal:

   ```powershell
   git clone <repository-url>
   cd <project-folder>
   ```

2. Compile all source files (excluding the reference file `src/chato.cpp`):

   ```powershell
   g++ -std=c++17 -Wall -Wextra src/main.cpp src/Graph.cpp src/Dijkstra.cpp src/FileManager.cpp src/UI.cpp src/Animation.cpp src/EmergencyServices.cpp src/Settings.cpp -o mint_maar.exe
   ```

3. Run the application:

   ```powershell
   .\mint_maar.exe
   ```

> **Note:** `data/airport_network.txt` and `data/emergency_location.txt` are created automatically on first run if they do not exist.

---

## Project Team

**MINT MAAR — BSE-25A**

| Name | Registration Number |
|---|---|
| Anas Abbasi | 2504626 |
| Ali Haider | 2504579 |
| Hassaan Naveed Abbasi | 2504623 |
| Ayan Gulfaraz | 2504581 |

Academic Project: **3rd Semester — Data Structures and Algorithms**.

---

## Technologies Used

- **Language:** C++ (C++17)
- **Compiler:** MinGW / MSYS2 `g++`
- **C++ Standard Library:** `<vector>`, `<queue>`, `<map>`, `<string>`, `<algorithm>`, `<limits>`, `<iomanip>`, `<iostream>`, `<fstream>`, `<sstream>`, `<chrono>`, `<thread>`, `<stdexcept>`, `<utility>`
- **Windows Console Headers:** `<windows.h>` (UTF-8 code page, console colours, cursor visibility, screen buffer size), `<conio.h>` (`_getch`, `_kbhit`), `<direct.h>` (`_mkdir`)

No external third-party libraries are required.

---

## Future Improvements

The following enhancements are **not currently implemented** and represent potential future extensions:

- Add and delete airport locations or roads directly from the Settings menu (with automatic persistence).
- Support temporary road closures or hazard blockages and re-route around blocked edges.
- Display alternative (2nd shortest / k-shortest) routes for comparison.
- Log dispatch history (timestamp, source, destination, route, and travel time) to a file.
- Cross-platform terminal support (Linux/macOS using ANSI escape sequences and `termios`).
