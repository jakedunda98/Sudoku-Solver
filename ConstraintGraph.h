#ifndef CONSTRAINT_GRAPH_H
#define CONSTRAINT_GRAPH_H

#include <vector>

class ConstraintGraph {
public:
    std::vector<int> getPeers(int cellIndex);
};

#endif