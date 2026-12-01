
#include "routing.h"
#include "min_heap.h"
#include <cmath>
#include <limits>

DijkstraResult dijkstra(
    const Graph& graph,
    int source,
    WeightMode mode
) {
    int n = graph.vertexCount();

    DijkstraResult result;

    result.costs.assign(
        n, std::numeric_limits<double>::infinity()
    );

    result.predecessors.assign(n, -1);
    result.predecessorEdges.assign(n, -1);

    if (source < 0 || source >= n) {
        return result;
    }

    MinHeap queue(n);

    result.costs[source] = 0.0;
    queue.insert(source, 0.0);

    // Greedily process the vertex with minimum cost.
    while (!queue.empty()) {
        HeapNode current = queue.extractMin();
        int u = current.vertex;

        const auto& edges = graph.neighbors(u);

        for (int i = 0;
             i < static_cast<int>(edges.size());
             ++i) {

            const Edge& edge = edges[i];
            int v = edge.to;

            // Select shortest or fastest edge weight.
            double weight =
                (mode == WeightMode::Distance)
                ? edge.distance
                : edge.distance / edge.speed;

            double candidate = result.costs[u] + weight;

            // Relax the edge.
            if (candidate < result.costs[v]) {
                result.costs[v] = candidate;
                result.predecessors[v] = u;
                result.predecessorEdges[v] = i;

                if (queue.contains(v)) {
                    queue.decreaseKey(v, candidate);
                } else {
                    queue.insert(v, candidate);
                }
            }
        }
    }

    return result;
}

RouteResult reconstructPath(
    const Graph& graph,
    int source,
    int destination,
    const DijkstraResult& result
) {
    int n = graph.vertexCount();

    // Validate vertex indices.
    if (source < 0 || source >= n ||
        destination < 0 || destination >= n) {
        return {};
    }

    // Validate the Dijkstra result.
    if (result.costs.size() != static_cast<std::size_t>(n) ||
        result.predecessors.size() != static_cast<std::size_t>(n) ||
        result.predecessorEdges.size() != static_cast<std::size_t>(n) ||
        !std::isfinite(result.costs[destination])) {
        return {};
    }

    std::vector<RouteLeg> reversedLegs;

    int current = destination;

    // Backtrack from destination to source.
    while (current != source) {
        if (reversedLegs.size() >= static_cast<std::size_t>(n)) {
            return {};
        }

        int previous = result.predecessors[current];
        int edgeIndex = result.predecessorEdges[current];

        if (previous < 0 || previous >= n) {
            return {};
        }

        const auto& edges = graph.neighbors(previous);

        if (edgeIndex < 0 ||
            edgeIndex >= static_cast<int>(edges.size()) ||
            edges[edgeIndex].to != current) {
            return {};
        }

        reversedLegs.push_back({
            previous,
            edges[edgeIndex]
        });

        current = previous;
    }

    RouteResult route;

    route.reachable = true;
    route.path.push_back(source);

    // Manually reverse the route into forward order.
    for (int i = static_cast<int>(reversedLegs.size()) - 1;
         i >= 0;
         --i) {

        const RouteLeg& leg = reversedLegs[i];

        route.legs.push_back(leg);
        route.path.push_back(leg.edge.to);

        route.totalDistance += leg.edge.distance;
        route.totalTime += leg.edge.distance / leg.edge.speed;
    }

    return route;
}

RouteResult findRoute(
    const Graph& graph,
    int source,
    int destination,
    WeightMode mode
) {
    return reconstructPath(
        graph,
        source,
        destination,
        dijkstra(graph, source, mode)
    );
}