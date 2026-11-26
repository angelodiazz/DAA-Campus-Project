#pragma once

#include "graph.h"
#include <vector>

enum class WeightMode {
    Distance,
    Time
};

struct DijkstraResult {
    std::vector<double> costs;
    std::vector<int> predecessors;
    std::vector<int> predecessorEdges;
};

struct RouteLeg {
    int from;
    Edge edge;
};

struct RouteResult {
    bool reachable = false;

    std::vector<int> path;
    std::vector<RouteLeg> legs;

    double totalDistance = 0.0;
    double totalTime = 0.0;
};

DijkstraResult dijkstra(
    const Graph& graph,
    int source,
    WeightMode mode
);

RouteResult reconstructPath(
    const Graph& graph,
    int source,
    int destination,
    const DijkstraResult& result
);

RouteResult findRoute(
    const Graph& graph,
    int source,
    int destination,
    WeightMode mode
);