#include "min_heap.h"
#include <stdexcept>

namespace {
    bool comesBefore(const HeapNode& a, const HeapNode& b) {
        if (a.cost == b.cost) {
            return a.vertex < b.vertex;
        }

        return a.cost < b.cost;
    }
}

MinHeap::MinHeap(int vertexCount) {
    if (vertexCount < 0) {
        throw std::invalid_argument("Invalid vertex count");
    }

    positions.assign(vertexCount, -1);
    heap.reserve(vertexCount);
}

bool MinHeap::empty() const {
    return heap.empty();
}

bool MinHeap::contains(int vertex) const {
    return vertex >= 0 &&
           vertex < static_cast<int>(positions.size()) &&
           positions[vertex] != -1;
}

void MinHeap::swapNodes(int first, int second) {
    HeapNode temp = heap[first];
    heap[first] = heap[second];
    heap[second] = temp;

    positions[heap[first].vertex] = first;
    positions[heap[second].vertex] = second;
}

void MinHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (!comesBefore(heap[index], heap[parent])) {
            break;
        }

        swapNodes(index, parent);
        index = parent;
    }
}

void MinHeap::heapifyDown(int index) {
    int size = static_cast<int>(heap.size());

    while (true) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size &&
            comesBefore(heap[left], heap[smallest])) {
            smallest = left;
        }

        if (right < size &&
            comesBefore(heap[right], heap[smallest])) {
            smallest = right;
        }

        if (smallest == index) {
            break;
        }

        swapNodes(index, smallest);
        index = smallest;
    }
}

void MinHeap::insert(int vertex, double cost) {
    if (vertex < 0 ||
        vertex >= static_cast<int>(positions.size())) {
        throw std::out_of_range("Invalid vertex");
    }

    if (contains(vertex)) {
        decreaseKey(vertex, cost);
        return;
    }

    heap.push_back({vertex, cost});

    int index = static_cast<int>(heap.size()) - 1;
    positions[vertex] = index;

    heapifyUp(index);
}

void MinHeap::decreaseKey(int vertex, double cost) {
    if (!contains(vertex)) {
        return;
    }

    int index = positions[vertex];

    if (cost >= heap[index].cost) {
        return;
    }

    heap[index].cost = cost;
    heapifyUp(index);
}

HeapNode MinHeap::extractMin() {
    if (empty()) {
        throw std::out_of_range("Heap is empty");
    }

    HeapNode minimum = heap[0];

    swapNodes(0, static_cast<int>(heap.size()) - 1);

    heap.pop_back();
    positions[minimum.vertex] = -1;

    if (!empty()) {
        heapifyDown(0);
    }

    return minimum;
}