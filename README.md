<div align="center">

# ✈️ MINT MAAR

**Airport Emergency Route Management System**

*Find the fastest emergency response route across an airport road network — right in your terminal.*

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus)
![Windows](https://img.shields.io/badge/Platform-Windows-0078D6?style=flat-square&logo=windows)
![DSA](https://img.shields.io/badge/3rd%20Sem-DSA%20Project-2E8B57?style=flat-square)
![BSE-25A](https://img.shields.io/badge/Class-BSE--25A-17A2B8?style=flat-square)

</div>

---

## 📖 About the Project

**MINT MAAR** is a C++17 console application built for our **3rd Semester Data Structures & Algorithms (DSA)** course. It models an 11-location, 20-road airport network as a weighted undirected graph and calculates the shortest emergency response route from the unit's current saved location. Once a route is selected, the app displays the estimated travel time, animates the emergency vehicle along the path, and saves the new location automatically.

---

## ✨ Key Features

- **Shortest Route Dispatch** — Calculates the fastest route using Dijkstra's algorithm and displays total estimated time.
- **2D Road Network Map** — Dynamic, colour-coded terminal map (`green` nodes, `white` roads, `cyan` travel times) generated straight from the graph.
- **Proportional Vehicle Animation** — Animates `[E=>]` along road segments scaled to actual travel times, followed by an arrival banner.
- **Live Road Updates** — Select any location and connected road via arrow keys to update bidirectional travel times on disk.
- **Persistent State** — Automatically saves and loads both the road network and the emergency unit's last location.
- **Smart Navigation & Safeguards** — Full arrow-key UI, same-location warnings, BFS connectivity checks, scrollable About screen, and double-`ESC` exit confirmation.

---

## 🧠 DSA Concepts

| Concept | Role in MINT MAAR | Complexity |
|---|---|---|
| **Weighted Undirected Graph** | Models 11 airport locations as vertices and 20 two-way roads as weighted edges. | `O(V + E)` space |
| **Adjacency List** | Stores each location's connected roads in `vector<vector<Edge>>`. | `O(V + E)` space |
| **Dijkstra's Algorithm** | Computes the minimum-travel-time route with early exit at the destination. | `O((V + E) log V)` time |
| **Min-Heap Priority Queue** | Picks the next closest unvisited location using `std::priority_queue`. | `O(log V)` per push/pop |
| **Path Reconstruction** | Traces `parent[]` back from destination to source to build the full route. | `O(V)` time |
| **BFS Connectivity Check** | Verifies all airport locations are reachable before rendering the 2D map. | `O(V + E)` time |

---

## 🖥️ Application Preview

**2D Airport Road Network** *(rendered live from the adjacency list — zero crossings, bidirectional roads)*

```text
        ┌──────(3m)─────[MG]──────────────────(3m)──────────────────[PA]
        │                 │                                         │││
        │                 │┌──────────────────(2m)──────────────────┘││
        │               (2m)                                         ││
        │                 ││                     ┌───────(3m)────────┘│
        │                 ││                     │                  (5m)
      [ES]─────(2m)─────[SC]───────(4m)───────[T1]───────(2m)───────[T2]
        │                                       │                   │ │
        │                                       │                   │ │
      (2m)                                    (4m)                  │ │
        │                                       │                   │ │
        │                                       │┌───────(3m)───────┘ │
        │                                       ││                  (6m)
      [FS]────────────────(5m)────────────────[CT]                  [CA]
       │ │                                      │                   │ │
       │ └───────────────(4m)─────────────────┐ │                   │ │
       │                                      │ │                   │ │
       │                                      (4m)                  │ │
       │                                      │ │                   │ │
       └──────(3m)──────[MA]───────(3m)───────[RA]──────(5m)────────┘ │
                          │                                           │
                          │                                           │
                          └───────────────────(2m)────────────────────┘
```

**Controls:** `↑ ↓` Navigate · `ENTER` Select · `ESC` Settings / Back · `ESC ESC` Exit confirmation

---

## 🚀 Installation & Usage

**Requirements:** Windows · MinGW / MSYS2 `g++` (C++17)

```powershell
# 1. Clone the repository
git clone https://github.com/AnasAbbasii/MintMaar.git
cd MintMaar

# 2. Compile
g++ -std=c++17 -Wall -Wextra src/main.cpp src/Graph.cpp src/Dijkstra.cpp src/FileManager.cpp src/UI.cpp src/Animation.cpp src/EmergencyServices.cpp src/Settings.cpp -o mint_maar.exe

# 3. Run
.\mint_maar.exe
```

> `data/airport_network.txt` and `data/emergency_location.txt` are auto-generated if missing.

---

## 📂 Project Structure

```text
MintMaar/
├── src/
│   ├── main.cpp               # App entry point & main menu loop
│   ├── Graph.h / .cpp         # Weighted undirected graph (adjacency list)
│   ├── Dijkstra.h / .cpp      # Min-heap Dijkstra & path reconstruction
│   ├── EmergencyServices.*    # Unit state & dispatch workflow
│   ├── Animation.h / .cpp     # Proportional vehicle movement animation
│   ├── FileManager.h / .cpp   # Persistent load/save file handling
│   ├── Settings.h / .cpp      # 2D map, road editor & About screen
│   ├── UI.h / .cpp            # Console colours, borders & Menu class
│   └── chato.cpp              # UI design reference (not compiled)
├── data/
│   ├── airport_network.txt    # Saved locations & road weights
│   └── emergency_location.txt # Last saved emergency unit location
├── mint_maar.exe              # Pre-built Windows executable
├── LICENSE
└── README.md
```

---

## 👥 Our Team

**MINT MAAR — BSE-25A** *(3rd Semester DSA Project)*

| Name | Registration Number |
|---|---|
| Anas Abbasi | 2504626 |
| Ali Haider | 2504579 |
| Hassaan Naveed Abbasi | 2504623 |
| Ayan Gulfaraz | 2504581 |
