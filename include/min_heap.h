#pragma once

#include <vector>

struct HeapNode {
    int vertex;
    double cost;
};

class MinHeap {
public:
    explicit MinHeap(int vertexCount);

    bool empty() const;
    bool contains(int vertex) const;

    void insert(int vertex, double cost);
    void decreaseKey(int vertex, double cost);

    HeapNode extractMin();

private:
    std::vector<HeapNode> heap;
    std::vector<int> positions;

    void heapifyUp(int index);
    void heapifyDown(int index);
    void swapNodes(int first, int second);
};