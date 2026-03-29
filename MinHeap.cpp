#include "MinHeap.h"
#include <algorithm>

void MinHeap::heapifyUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[i].options < heap[parent].options) {
            std::swap(heap[i], heap[parent]);
            i = parent;
        } else break;
    }
}

void MinHeap::heapifyDown(int i) {
    int size = heap.size();

    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < size && heap[left].options < heap[smallest].options)
            smallest = left;

        if (right < size && heap[right].options < heap[smallest].options)
            smallest = right;

        if (smallest != i) {
            std::swap(heap[i], heap[smallest]);
            i = smallest;
        } else break;
    }
}

void MinHeap::push(Node n) {
    heap.push_back(n);
    heapifyUp(heap.size() - 1);
}

Node MinHeap::pop() {
    Node root = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    heapifyDown(0);
    return root;
}

bool MinHeap::empty() {
    return heap.empty();
}