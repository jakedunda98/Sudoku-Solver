#include "PuzzleGenerator.h"
#include "Solver.h"
#include <vector>
#include <algorithm>
#include <random>

bool PuzzleGenerator::fillBoard(SudokuBoard& board) {
    for (int i = 0; i < 81; i++) {
        int row = i / 9;
        int col = i % 9;

        if (board.getValue(row, col) == 0) {
            std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};

            std::random_device rd;
            std::mt19937 gen(rd());
            std::shuffle(nums.begin(), nums.end(), gen);

            for (int num : nums) {
                if (board.isSafePlacement(row, col, num)) {
                    board.setValue(row, col, num);

                    if (fillBoard(board)) {
                        return true;
                    }

                    board.setValue(row, col, 0);
                }
            }

            return false;
        }
    }

    return true;
}

SudokuBoard PuzzleGenerator::generatePuzzle(int difficulty) {
    SudokuBoard board;
    fillBoard(board);

    int removeCount;

    if (difficulty == 1) {
        removeCount = 30;   // Easy
    } else if (difficulty == 2) {
        removeCount = 45;   // Medium
    } else {
        removeCount = 55;   // Hard
    }

    std::random_device rd;
    std::mt19937 gen(rd());

    while (removeCount > 0) {
        int row = gen() % 9;
        int col = gen() % 9;

        if (board.getValue(row, col) != 0) {
            board.setValue(row, col, 0);
            removeCount--;
        }
    }

    return board;
}

std::string PuzzleGenerator::classifyPuzzle(const SudokuBoard& board) {
    int emptyCount = 0;

    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board.getValue(row, col) == 0) {
                emptyCount++;
            }
        }
    }

    SudokuBoard temp = board;
    Solver solver;

    if (!solver.solve(temp)) {
        return "Unsolvable";
    }

    if (emptyCount <= 35) {
        return "Easy";
    } else if (emptyCount <= 50) {
        return "Medium";
    } else {
        return "Hard";
    }
}

SudokuBoard PuzzleGenerator::makeUnsolvable(SudokuBoard board) {
    int firstCol = -1;
    int value = 0;

    // Find the first non-empty value in row 0
    for (int col = 0; col < 9; col++) {
        if (board.getValue(0, col) != 0) {
            firstCol = col;
            value = board.getValue(0, col);
            break;
        }
    }

    // Put the same value in another empty spot in row 0
    if (firstCol != -1) {
        for (int col = 0; col < 9; col++) {
            if (col != firstCol && board.getValue(0, col) == 0) {
                board.setValue(0, col, value);
                break;
            }
        }
    }

    return board;
}