# FGCU Campus Routes

C++ based program for finding most effective walking paths on campus of Florida Gulf Coast University.

## Overview

In the program, the FGCU campus is presented as a weighted directed graph which includes 80 nodes and 288 directed connections.

The program offers shortest distance routes, fastest time routes, and campus tours using the graphical user interface web-site.

The assignment shows how graph theory, computational optimization, and data structures can be used in practice.

## Features

- Weighted directed graph constructed from campus CSV data
- Shortest-distance route calculation
- Fastest-time route calculation
- Indexed binary min-heap with decrease-key operations
- Dijkstra's shortest-path algorithm
- Exact Traveling Salesman Problem (TSP) optimization
- Nearest Neighbor heuristic
- Tour distance and approximation ratio comparison
- Detailed walking directions and individual route segments
- Interactive browser-based interface

## System Architecture

```mermaid
flowchart TD
    UI[Browser Interface]
    PY[Python Local Web Server]
    CPP[C++20 Application]
    G[Graph Representation]
    R[Dijkstra Routing Engine]
    T[Tour Optimization Engine]
    H[Indexed Min-Heap]
    CSV[Campus CSV Dataset]

    UI <-->|HTTP and JSON| PY
    PY <-->|Subprocess and JSON| CPP
    CPP --> G
    CPP --> R
    CPP --> T
    R --> H
    R --> G
    T --> R
    G --> CSV
```

The browser communicates with a local Python server, which invokes the compiled C++ application. Route calculations and tour optimization are performed by the C++ backend, with results returned to the frontend as JSON.

## Technologies

| Technology | Purpose |
|---|---|
| C++20 | Algorithms and backend implementation |
| Python 3 | Local web server and backend integration |
| HTML | Interface structure |
| CSS | Interface styling |
| JavaScript | Interactive functionality |
| CMake | Build configuration |
| CSV | Campus graph dataset |
| Git | Version control |

## Graph Representation

The campus network contains:

- 80 distinct locations
- 288 directed edges
- Distance-based edge weights
- Travel-time-based edge weights
- Directional walking information

Campus locations are sorted using merge sort, deduplicated, and accessed through binary search.

An adjacency-list representation provides efficient storage and traversal of the campus network.

## Routing Engine

The routing engine uses Dijkstra's algorithm with an indexed binary min-heap.

Two routing modes are supported:

- Shortest Distance: minimizes total walking distance.
- Fastest Time: minimizes estimated travel time using distance divided by walking speed.

Path reconstruction uses predecessor information to recover the complete route and its individual walking segments.

## Campus Tour Optimization

The application compares two approaches to the Traveling Salesman Problem.

### Exact Brute Force

Evaluates every possible ordering of the selected stops to determine the minimum-distance closed tour.

### Nearest Neighbor

Uses a greedy heuristic that repeatedly selects the closest unvisited stop.

The comparison illustrates the trade-off between exact optimization and computational efficiency.

The current application supports up to seven additional tour stops.

## Algorithm Complexity

| Algorithm | Time Complexity |
|---|---|
| Merge Sort | O(E log E) |
| Binary Search | O(log V) |
| Heap Insertion | O(log V) |
| Heap Extraction | O(log V) |
| Heap Decrease-Key | O(log V) |
| Dijkstra | O((V + E) log V) |
| Path Reconstruction | O(V) |
| Tour Distance Preprocessing | O((k + 1)(V + E) log V) |
| Brute Force TSP | O(k × k!) |
| Nearest Neighbor | O(k²) |

Where:

- V = number of vertices
- E = number of directed edges
- k = number of additional tour stops

Tour algorithm complexities exclude distance-table preprocessing and final walking-path reconstruction.

## Example Results

### Route Comparison

Starting location: Holmes Hall

Destination: Library

| Routing Mode | Distance | Estimated Time |
|---|---:|---:|
| Shortest Distance | 191.48 m | 106.7 s |
| Fastest Time | 220.05 m | 77.3 s |

The fastest route is approximately 27.6% faster despite covering a greater distance.

### Tour Optimization

| Test Case | Exact Distance | Nearest Neighbor | Approximation Ratio | Permutations |
|---|---:|---:|---:|---:|
| Tour A | 1,561.99 m | 1,668.96 m | 1.068 | 120 |
| Tour B | 690.07 m | 709.59 m | 1.028 | 6 |

Tour A starts at Holmes Hall and visits Library, Alico Arena, Student Union, Lutgert Hall, and SOVI.

Tour B starts at Library and visits Holmes Hall, Lutgert Hall, and Student Union.

Both tours return to their starting locations.

The approximation ratio represents the heuristic tour distance divided by the optimal tour distance.

## Repository Structure

```text
DAA-Campus-Project/
├── src/
│   ├── main.cpp
│   ├── graph.cpp
│   ├── min_heap.cpp
│   ├── routing.cpp
│   └── tour.cpp
├── include/
├── data/
│   └── fgcu_campus.csv
├── frontend/
│   └── index.html
├── run_local_server.py
├── CMakeLists.txt
└── README.md
```

## Build and Run

### Requirements

- C++20-compatible compiler
- CMake 3.20 or newer
- Python 3
- Modern web browser

### Clone the Repository

```bash
git clone https://github.com/angelodiazz/DAA-Campus-Project.git
cd DAA-Campus-Project
```

### Build and Launch

```bash
python3 run_local_server.py
```

On Windows, the Python command may instead be:

```bash
python run_local_server.py
```

The script configures and builds the C++ application using CMake before starting the local web server.

Open the following address in a browser:

http://127.0.0.1:8000

Press Ctrl+C in the terminal to stop the server.

A compatible CMake configuration must place the executable directly in the build directory, as expected by the server script.

### Manual Build

```bash
cmake -S . -B build
cmake --build build --config Release
```

## Engineering Value

- Efficient graph representation
- Custom data structure implementation
- Algorithm selection and complexity analysis
- Greedy and exact optimization techniques
- Modular C++ software design
- Backend and frontend integration
- Computational trade-off evaluation

## Educational Context

- University: Florida Gulf Coast University
- Course: COT 3400 — Design & Analysis of Algorithms
- Semester: Fall 2026
- Project Type: Academic Group Project
