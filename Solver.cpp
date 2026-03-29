#include "Solver.h"
#include "MinHeap.h"

bool Solver::isValidPlacementIgnoringSelf(const SudokuBoard& board, int row, int col, int num) {
    for (int i = 0; i < 9; i++) {
        if (i != col && board.getValue(row, i) == num) {
            return false;
        }
        if (i != row && board.getValue(i, col) == num) {
            return false;
        }
    }

    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    for (int i = startRow; i < startRow + 3; i++) {
        for (int j = startCol; j < startCol + 3; j++) {
            if ((i != row || j != col) && board.getValue(i, j) == num) {
                return false;
            }
        }
    }

    return true;
}

bool Solver::isValidBoard(const SudokuBoard& board) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            int value = board.getValue(row, col);

            if (value != 0) {
                if (!isValidPlacementIgnoringSelf(board, row, col, value)) {
                    return false;
                }
            }
        }
    }

    return true;
}

bool Solver::solve(SudokuBoard& board) {
    recursiveCalls++;

    // Reject invalid starting or intermediate boards immediately
    if (!isValidBoard(board)) {
        return false;
    }

    MinHeap heap;

    for (int i = 0; i < 81; i++) {
        int row = i / 9;
        int col = i % 9;

        if (board.getValue(row, col) == 0) {
            int count = 0;

            for (int num = 1; num <= 9; num++) {
                if (board.isSafePlacement(row, col, num)) {
                    count++;
                }
            }

            heap.push({i, count});
        }
    }

    if (heap.empty()) {
        return true;
    }

    Node best = heap.pop();
    int row = best.index / 9;
    int col = best.index % 9;

    for (int num = 1; num <= 9; num++) {
        if (board.isSafePlacement(row, col, num)) {
            board.setValue(row, col, num);

            if (solve(board)) {
                return true;
            }

            board.setValue(row, col, 0);
        }
    }

    backtracks++;
    return false;
}