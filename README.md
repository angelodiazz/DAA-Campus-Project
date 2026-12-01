# DAA Campus Project

FGCU campus navigation and tour optimization application.

## Course
COT 3400 - Design & Analysis of Algorithms
Florida Gulf Coast University
Fall 2026

## Technologies
- C++20 algorithms and data structures
- CMake build system
- Python 3 standard-library local web server
- HTML, CSS, and JavaScript front end
The browser interface sends requests to a small local Python server. The server invokes the compiled C++ program; the route and tour calculations are performed by the C++ implementation

## Components
1. Graph Representation
2. Routing Engine
3. Campus Tour (TSP)

## Features
1. Load the supplied FGCU campus CSV and build the directed adjacency-list graph.
2. Find shortest-distance and fastest-time routes using an indexed min-heap and Dijkstra's algorithm.
3. Compare a minimum-distance campus tour using exhaustive brute force and Nearest Neighbor.
4. Display the route order, distance, time, approximation ratio, and individual walkway segments.

## Notes about the algorithms
- The CSV contains 288 directed records for the campus connections and the graph contains 80 distinct locations.
- Shortest route uses edge distance in meters as the Dijkstra weight.
- Fastest route uses edge travel time (`distance / speed`) as the Dijkstra weight.
- The tour distance table stores only the selected start and stops. Dijkstra is run once from each selected location.
- Brute force fixes the starting location and checks every permutation of the additional stops.
- Nearest Neighbor repeatedly chooses the closest unvisited stop. Equal-distance choices use alphabetical building order (the graph's vertex indices are alphabetical).
- The approximation ratio is `Nearest Neighbor distance / optimal distance`.
