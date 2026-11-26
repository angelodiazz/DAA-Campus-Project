#pragma once

#include <string>
#include <vector>

struct Edge {
    int to;
    std::string heading;
    double distance;
    double speed;
};

class Graph {
public:
    bool loadCSV(const std::string& filename);

    int vertexCount() const;
    int edgeCount() const;

    int findVertex(const std::string& name) const;
    const std::string& vertexName(int index) const;

    const std::vector<Edge>& neighbors(int index) const;

private:
    std::vector<std::string> vertices;
    std::vector<std::vector<Edge>> adjacencyList;
};