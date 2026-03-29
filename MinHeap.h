#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include <vector>

struct Node {
    int index;
    int options;
};

class MinHeap {
private:
    std::vector<Node> heap;

    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    void push(Node n);
    Node pop();
    bool empty();
};

#endif