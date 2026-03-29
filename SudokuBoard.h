#ifndef SUDOKU_BOARD_H
#define SUDOKU_BOARD_H

class SudokuBoard {
private:
    int grid[9][9];

public:
    SudokuBoard();

    void loadFromString(const char* str);
    void printBoard() const;

    int getValue(int row, int col) const;
    void setValue(int row, int col, int val);

    bool isSafePlacement(int row, int col, int num) const;
};

#endif