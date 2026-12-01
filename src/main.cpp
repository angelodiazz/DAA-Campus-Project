#include "../include/graph.h"
#include "../include/routing.h"
#include "../include/tour.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::string jsonEscape(const std::string& value) {
    std::string escaped;
    for (size_t i = 0; i < value.size(); ++i) {
        char ch = value[i];
        if (ch == '"') {
            escaped += "\\\"";
        } else if (ch == '\\') {
            escaped += "\\\\";
        } else if (ch == '\n') {
            escaped += "\\n";
        } else if (ch == '\r') {
            escaped += "\\r";
        } else if (ch == '\t') {
            escaped += "\\t";
        } else {
            escaped += ch;
        }
    }
    return escaped;
}

void printStringArray(const Graph& graph, const std::vector<int>& order) {
    std::cout << "[";
    for (size_t i = 0; i < order.size(); ++i) {
        if (i > 0) {
            std::cout << ",";
        }
        std::cout << "\"" << jsonEscape(graph.vertexName(order[i])) << "\"";
    }
    std::cout << "]";
}

void printRouteLegs(const Graph& graph, const std::vector<RouteLeg>& legs) {
    std::cout << "[";
    for (size_t i = 0; i < legs.size(); ++i) {
        if (i > 0) {
            std::cout << ",";
        }
        const RouteLeg& leg = legs[i];
        std::cout << "{"
                  << "\"from\":\"" << jsonEscape(graph.vertexName(leg.from)) << "\","
                  << "\"to\":\"" << jsonEscape(graph.vertexName(leg.edge.to)) << "\","
                  << "\"heading\":\"" << jsonEscape(leg.edge.heading) << "\","
                  << "\"distance\":" << leg.edge.distance << ","
                  << "\"seconds\":" << (leg.edge.distance / leg.edge.speed)
                  << "}";
    }
    std::cout << "]";
}

void printRouteResult(const Graph& graph, const RouteResult& route) {
    std::cout << "{\"reachable\":" << (route.reachable ? "true" : "false") << ",\"path\":";
    printStringArray(graph, route.path);
    std::cout << ",\"legs\":";
    printRouteLegs(graph, route.legs);
    std::cout << ",\"totalDistance\":" << route.totalDistance
              << ",\"totalTime\":" << route.totalTime << "}";
}

void printTourResult(const Graph& graph, const TourResult& tour) {
    std::cout << "{\"order\":";
    printStringArray(graph, tour.order);
    std::cout << ",\"legs\":";
    printRouteLegs(graph, tour.legs);
    std::cout << ",\"totalDistance\":" << tour.totalDistance
              << ",\"ordersChecked\":" << tour.ordersChecked << "}";
}

}  // namespace

int main(int argc, char* argv[]) {
    std::cout << std::fixed << std::setprecision(2);

    if (argc < 3) {
        std::cout << "{\"error\":\"Usage: campus_cli <buildings|route|tour> <csv> ...\"}";
        return 1;
    }

    std::string command = argv[1];
    std::string csvFilename = argv[2];

    Graph graph;
    if (!graph.loadCSV(csvFilename)) {
        std::cout << "{\"error\":\"Could not load campus CSV file\"}";
        return 1;
    }

    if (command == "buildings") {
        std::cout << "[";
        for (int i = 0; i < graph.vertexCount(); ++i) {
            if (i > 0) {
                std::cout << ",";
            }
            std::cout << "\"" << jsonEscape(graph.vertexName(i)) << "\"";
        }
        std::cout << "]";
        return 0;
    }

    if (command == "route") {
        if (argc != 6) {
            std::cout << "{\"error\":\"Route requires a start, destination, and distance or time mode\"}";
            return 1;
        }

        int source = graph.findVertex(argv[3]);
        int destination = graph.findVertex(argv[4]);
        if (source == -1 || destination == -1) {
            std::cout << "{\"error\":\"Unknown building name\"}";
            return 1;
        }

        std::string modeName = argv[5];
        WeightMode mode;
        if (modeName == "distance") {
            mode = WeightMode::Distance;
        } else if (modeName == "time") {
            mode = WeightMode::Time;
        } else {
            std::cout << "{\"error\":\"Route mode must be distance or time\"}";
            return 1;
        }

        RouteResult route = findRoute(graph, source, destination, mode);
        printRouteResult(graph, route);
        return route.reachable ? 0 : 2;
    }

    if (command == "tour") {
        if (argc < 5 || argc > 11) {
            std::cout << "{\"error\":\"Tour requires a start and between 1 and 7 stops\"}";
            return 1;
        }

        int start = graph.findVertex(argv[3]);
        if (start == -1) {
            std::cout << "{\"error\":\"Unknown starting building\"}";
            return 1;
        }

        std::vector<int> stops;
        for (int i = 4; i < argc; ++i) {
            int stop = graph.findVertex(argv[i]);
            if (stop == -1) {
                std::cout << "{\"error\":\"Unknown stop: " << jsonEscape(argv[i]) << "\"}";
                return 1;
            }
            stops.push_back(stop);
        }

        TourComparison comparison = compareTours(graph, start, stops);
        std::cout << "{\"reachable\":" << (comparison.reachable ? "true" : "false")
                  << ",\"optimal\":";
        printTourResult(graph, comparison.optimal);
        std::cout << ",\"nearestNeighbor\":";
        printTourResult(graph, comparison.nearestNeighbor);
        std::cout << ",\"ratio\":" << std::setprecision(3) << comparison.ratio
                  << std::setprecision(2) << "}";
        return comparison.reachable ? 0 : 2;
    }

    std::cout << "{\"error\":\"Unknown command\"}";
    return 1;
}
