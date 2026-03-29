#ifndef SOLVER_H
#define SOLVER_H

#include "SudokuBoard.h"

class Solver {
public:
    int recursiveCalls = 0;
    int backtracks = 0;

    bool solve(SudokuBoard& board);
    bool isValidBoard(const SudokuBoard& board);

private:
    bool isValidPlacementIgnoringSelf(const SudokuBoard& board, int row, int col, int num);
};

#endif