#ifndef CONSTRAINTGRAPH_H
#define CONSTRAINTGRAPH_H

#include <vector>
#include "SudokuBoard.h"

class ConstraintGraph {
private:
    std::vector<std::vector<int>> adjacencyList;

public:
    ConstraintGraph();
    const std::vector<int>& getPeers(int cell) const;

    bool isSafePlacement(const SudokuBoard& board, int row, int col, int num) const;
};

#endif