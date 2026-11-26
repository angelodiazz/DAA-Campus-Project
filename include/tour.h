#pragma once

#include "routing.h"
#include <vector>

using DistanceTable =
    std::vector<std::vector<double>>;

struct TourResult {
    std::vector<int> order;
    std::vector<RouteLeg> legs;

    double totalDistance = 0.0;
    int ordersChecked = 0;
};

struct TourComparison {
    bool reachable = false;

    TourResult optimal;
    TourResult nearestNeighbor;

    double ratio = 0.0;
};

TourResult bruteForceTour(
    const std::vector<int>& locations,
    const DistanceTable& distances
);

TourResult nearestNeighborTour(
    const std::vector<int>& locations,
    const DistanceTable& distances
);

TourComparison compareTours(
    const Graph& graph,
    int start,
    const std::vector<int>& stops
);