#include "Solver.h"

Solver::Solver(SudokuBoard& b) : board(b) {}

bool Solver::solveRecursive() {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {

            if (board.isEmpty(row, col)) {

                for (int num = 1; num <= 9; num++) {

                   if (graph.isSafePlacement(board, row, col, num)) {
                        board.setValue(row, col, num);

                        if (solveRecursive())
                            return true;

                        board.setValue(row, col, 0);
                    }
                }
                return false;
            }
        }
    }
    return true;
}

bool Solver::solve() {
    return solveRecursive();
}