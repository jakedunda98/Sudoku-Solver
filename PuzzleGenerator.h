#ifndef PUZZLE_GENERATOR_H
#define PUZZLE_GENERATOR_H

#include "SudokuBoard.h"
#include <string>

class PuzzleGenerator {
public:
    SudokuBoard generatePuzzle(int difficulty);
    std::string classifyPuzzle(const SudokuBoard& board);
    SudokuBoard makeUnsolvable(SudokuBoard board);

private:
    bool fillBoard(SudokuBoard& board);
};

#endif