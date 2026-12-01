#include "graph.h"
#include "routing.h"
#include "tour.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool readInteger(const std::string& prompt, int minimum, int maximum, int& value) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) return false;
        std::istringstream input(line);
        char extra;
        if (input >> value && !(input >> extra) && value >= minimum && value <= maximum) {
            return true;
        }
        std::cout << "Enter a number from " << minimum << " to " << maximum << ".\n";
    }
}

int readBuilding(const Graph& graph, const std::string& prompt) {
    std::string name;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, name)) return -1;
        const int index = graph.findVertex(name);
        if (index != -1) return index;
        std::cout << "Unknown building: " << name << ". Please try again.\n";
    }
}

void printRoute(const Graph& graph, const RouteResult& route) {
    if (!route.reachable) {
        std::cout << "No route found.\n";
        return;
    }
    for (const auto& leg : route.legs) {
        std::cout << graph.vertexName(leg.from) << "    "
                  << leg.edge.heading << ' ' << std::fixed << std::setprecision(2)
                  << leg.edge.distance << " m -> " << graph.vertexName(leg.edge.to) << '\n';
    }
    const long long seconds = std::llround(route.totalTime);
    std::cout << "Total distance: " << std::fixed << std::setprecision(2)
              << route.totalDistance << " m\n";
    std::cout << "Total time: " << std::setprecision(1) << route.totalTime
              << " s (" << seconds / 60 << " min " << seconds % 60 << " s)\n";
}

void printTour(const Graph& graph, const std::string& label, const TourResult& tour) {
    std::cout << label << ": ";
    for (std::size_t i = 0; i < tour.order.size(); ++i) {
        if (i != 0) std::cout << ", ";
        std::cout << graph.vertexName(tour.order[i]);
    }
    std::cout << "\n  Total: " << std::fixed << std::setprecision(2)
              << tour.totalDistance << " m";
    if (tour.ordersChecked > 0) {
        std::cout << " (brute force: " << tour.ordersChecked << " orders)";
    }
    std::cout << '\n';
}

bool routeQuery(const Graph& graph) {
    const int from = readBuilding(graph, "From: ");
    if (from == -1) return false;
    const int to = readBuilding(graph, "To: ");
    if (to == -1) return false;
    int mode;
    if (!readInteger("1. Shortest distance\n2. Fastest time\nSelect: ", 1, 2, mode)) return false;
    const WeightMode weight = mode == 1 ? WeightMode::Distance : WeightMode::Time;
    std::cout << '\n' << (mode == 1 ? "Shortest" : "Fastest") << " route, "
              << graph.vertexName(from) << " to " << graph.vertexName(to) << ":\n";
    printRoute(graph, findRoute(graph, from, to, weight));
    return true;
}

bool tourQuery(const Graph& graph) {
    const int start = readBuilding(graph, "Starting building: ");
    if (start == -1) return false;
    int count;
    if (!readInteger("Number of additional stops (1-7): ", 1, 7, count)) return false;
    std::vector<int> stops;
    while (static_cast<int>(stops.size()) < count) {
        const int stop = readBuilding(graph, "Stop " + std::to_string(stops.size() + 1) + ": ");
        if (stop == -1) return false;
        bool duplicate = stop == start;
        for (int existing : stops) {
            if (stop == existing) duplicate = true;
        }
        if (duplicate) {
            std::cout << "Choose a different building; stops must be distinct from each other and the start.\n";
            continue;
        }
        stops.push_back(stop);
    }

    const TourComparison result = compareTours(graph, start, stops);
    if (!result.reachable) {
        std::cout << "No complete tour found.\n";
        return true;
    }
    std::cout << '\n';
    printTour(graph, "Optimal", result.optimal);
    printTour(graph, "Nearest neighbor", result.nearestNeighbor);
    std::cout << "Ratio: " << std::fixed << std::setprecision(3) << result.ratio << '\n';
    return true;
}

} // namespace

int main(int argc, char* argv[]) {
    Graph graph;
    const std::string filename = argc > 1 ? argv[1] : "data/fgcu_campus.csv";
    if (!graph.loadCSV(filename)) {
        std::cerr << "Could not load " << filename << '\n';
        return 1;
    }

    std::cout << "FGCU Campus Routes\nLoaded " << graph.vertexCount()
              << " locations and " << graph.edgeCount() << " directed edges.\n";
    while (true) {
        int choice;
        if (!readInteger("\n1. Route query\n2. Campus tour\n3. Exit\nSelect: ", 1, 3, choice)) break;
        if (choice == 3) break;
        if (choice == 1 && !routeQuery(graph)) break;
        if (choice == 2 && !tourQuery(graph)) break;
    }
    return 0;
}