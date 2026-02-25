#include "SudokuBoard.h"

SudokuBoard::SudokuBoard() {
    board = std::vector<std::vector<int>>(9, std::vector<int>(9, 0));
}

void SudokuBoard::loadBoard(const std::vector<std::vector<int>>& input) {
    board = input;
}

void SudokuBoard::printBoard() const {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            std::cout << board[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

bool SudokuBoard::isValid(int row, int col, int num) const {
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num || board[i][col] == num)
            return false;
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[startRow + i][startCol + j] == num)
                return false;

    return true;
}

bool SudokuBoard::isEmpty(int row, int col) const {
    return board[row][col] == 0;
}

void SudokuBoard::setValue(int row, int col, int num) {
    board[row][col] = num;
}

int SudokuBoard::getValue(int row, int col) const {
    return board[row][col];
}