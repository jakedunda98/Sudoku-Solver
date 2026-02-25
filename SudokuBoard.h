#ifndef SUDOKUBOARD_H
#define SUDOKUBOARD_H

#include <vector>
#include <iostream>

class SudokuBoard {
private:
    std::vector<std::vector<int>> board;

public:
    SudokuBoard();
    void loadBoard(const std::vector<std::vector<int>>& input);
    void printBoard() const;

    bool isValid(int row, int col, int num) const;
    bool isEmpty(int row, int col) const;
    void setValue(int row, int col, int num);
    int getValue(int row, int col) const;
};

#endif