#include "tour.h"
#include <cmath>
#include <limits>

namespace {

// Table indices refer to positions in locations; order stores graph vertex IDs.
constexpr double EPS = 1e-9;

//Validates the distance table: up to 7 stops, finite and non-negative distances
bool validTable(const std::vector<int>& locations, const DistanceTable& distances) {
    const auto n = locations.size();
    if (n < 2 || n > 8 || distances.size() != n) return false;
    for (const auto& row : distances) {
        if (row.size() != n) return false;
        for (double cost : row) {
            if (!std::isfinite(cost) || cost < 0.0) return false;
        }
    }
    return true;
}

bool alphabeticallyEarlier(const std::vector<int>& a, const std::vector<int>& b) {
    if (b.empty()) return true;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) return a[i] < b[i];
    }
    return false;
}

// Generate each permutation manually, keeping the starting location fixed.
// Generates every possible tour order
// O(k•k!)
void enumerateTours(const std::vector<int>& locations,
                    const DistanceTable& distances,
                    std::vector<int>& current,
                    std::vector<bool>& used,
                    TourResult& best) {
    const int n = static_cast<int>(locations.size());
    if (static_cast<int>(current.size()) == n) {
        double cost = 0.0;
        for (int i = 1; i < n; ++i) {
            cost += distances[current[i - 1]][current[i]];
        }
        cost += distances[current.back()][0];
        ++best.ordersChecked;

        std::vector<int> candidate;
        for (int index : current) candidate.push_back(locations[index]);
        candidate.push_back(locations[0]);

        if (cost < best.totalDistance - EPS ||
            (std::abs(cost - best.totalDistance) <= EPS &&
             alphabeticallyEarlier(candidate, best.order))) {
            best.totalDistance = cost;
            best.order = candidate;
             }
        return;
    }

    for (int next = 1; next < n; ++next) {
        if (used[next]) continue;
        used[next] = true;
        current.push_back(next);
        enumerateTours(locations, distances, current, used, best);
        current.pop_back();
        used[next] = false;
    }
}

// Reconstructs walking path from the original campus graph after finding the best order of buildings
// // O(kV + k^2)
bool expandTour(const Graph& graph,
                const std::vector<int>& locations,
                const std::vector<DijkstraResult>& trees,
                TourResult& tour) {
    for (std::size_t i = 1; i < tour.order.size(); ++i) {
        const int from = tour.order[i - 1];
        const int to = tour.order[i];
        std::size_t index = 0;
        while (index < locations.size() && locations[index] != from) ++index;
        if (index == locations.size()) return false;

        const RouteResult route = reconstructPath(graph, from, to, trees[index]);
        if (!route.reachable) return false;
        for (const auto& leg : route.legs) tour.legs.push_back(leg);
    }
    return true;
}
}

// Finds optimal tour from all possibilities
// O(k•k!)
TourResult bruteForceTour(const std::vector<int>& locations,
                          const DistanceTable& distances) {
    TourResult best;
    best.totalDistance = std::numeric_limits<double>::infinity();
    if (!validTable(locations, distances)) return best;

    std::vector<int> current{0};
    std::vector<bool> used(locations.size(), false);
    used[0] = true;
    enumerateTours(locations, distances, current, used, best);
    return best;
}

//Chooses closest unisited stop
// Thetha(k^2)
TourResult nearestNeighborTour(const std::vector<int>& locations,
                               const DistanceTable& distances) {
    TourResult result;
    if (!validTable(locations, distances)) {
        result.totalDistance = std::numeric_limits<double>::infinity();
        return result;
    }

    const int n = static_cast<int>(locations.size());
    std::vector<bool> visited(n, false);
    int current = 0;
    visited[0] = true;
    result.order.push_back(locations[0]);

    for (int step = 1; step < n; ++step) {
        int next = -1;
        double best = std::numeric_limits<double>::infinity();
        for (int j = 1; j < n; ++j) {
            if (visited[j]) continue;
            const double cost = distances[current][j];
            if (next == -1 || cost < best - EPS ||
                (std::abs(cost - best) <= EPS && locations[j] < locations[next])) {
                best = cost;
                next = j;
            }
        }
        if (next == -1) return {};
        result.totalDistance += best;
        result.order.push_back(locations[next]);
        visited[next] = true;
        current = next;
    }

    result.totalDistance += distances[current][0];
    result.order.push_back(locations[0]);
    return result;
}

// Coordinates both algorithms and compare results
//O((k+1)(V+E)logV + k•k!)
TourComparison compareTours(const Graph& graph, int start,
                            const std::vector<int>& stops) {
    TourComparison result;
    const int vertexCount = graph.vertexCount();
    if (start < 0 || start >= vertexCount || stops.empty() || stops.size() > 7) {
        return result;
    }

    // Validate distinct stops and build the selected-location list.
    std::vector<int> locations{start};
    for (int stop : stops) {
        if (stop < 0 || stop >= vertexCount) return result;
        for (int existing : locations) {
            if (stop == existing) return result;
        }
        locations.push_back(stop);
    }

    const std::size_t n = locations.size();
    DistanceTable distances(n, std::vector<double>(n, 0.0));
    std::vector<DijkstraResult> trees;
    trees.reserve(n);

    // Run Dijkstra once per selected location and cache its predecessor tree.
    for (std::size_t i = 0; i < n; ++i) {
        trees.push_back(dijkstra(graph, locations[i], WeightMode::Distance));
        const auto& tree = trees.back();
        for (std::size_t j = 0; j < n; ++j) {
            distances[i][j] = tree.costs[locations[j]];
            if (!std::isfinite(distances[i][j])) return result;
        }
    }

    result.optimal = bruteForceTour(locations, distances);
    result.nearestNeighbor = nearestNeighborTour(locations, distances);
    if (result.optimal.order.empty() || result.nearestNeighbor.order.empty()) return {};

    if (!expandTour(graph, locations, trees, result.optimal) ||
        !expandTour(graph, locations, trees, result.nearestNeighbor)) return {};

    result.ratio = result.optimal.totalDistance > 0.0
        ? result.nearestNeighbor.totalDistance / result.optimal.totalDistance
        : 1.0;
    result.reachable = true;
    return result;
}
