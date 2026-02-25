#ifndef SOLVER_H
#define SOLVER_H

#include "SudokuBoard.h"
#include "ConstraintGraph.h"

class Solver {
private:
    SudokuBoard& board;
    ConstraintGraph graph;

    bool solveRecursive();

public:
    Solver(SudokuBoard& b);
    bool solve();
};

#endif