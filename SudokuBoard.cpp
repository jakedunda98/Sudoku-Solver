#include "SudokuBoard.h"
#include <iostream>

SudokuBoard::SudokuBoard() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = 0;
        }
    }
}

void SudokuBoard::loadFromString(const char* str) {
    for (int i = 0; i < 81; i++) {
        grid[i / 9][i % 9] = str[i] - '0';
    }
}

void SudokuBoard::printBoard() const {
    for (int i = 0; i < 9; i++) {
        if (i % 3 == 0) {
            std::cout << "-------------------------\n";
        }

        for (int j = 0; j < 9; j++) {
            if (j % 3 == 0) {
                std::cout << "| ";
            }
            std::cout << grid[i][j] << " ";
        }
        std::cout << "|\n";
    }
    std::cout << "-------------------------\n";
}

int SudokuBoard::getValue(int row, int col) const {
    return grid[row][col];
}

void SudokuBoard::setValue(int row, int col, int val) {
    grid[row][col] = val;
}

bool SudokuBoard::isSafePlacement(int row, int col, int num) const {
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == num) {
            return false;
        }
        if (grid[i][col] == num) {
            return false;
        }
    }

    int startRow = row - (row % 3);
    int startCol = col - (col % 3);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[startRow + i][startCol + j] == num) {
                return false;
            }
        }
    }

    return true;
}