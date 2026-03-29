#include <iostream>
#include <chrono>
#include <string>
#include "SudokuBoard.h"
#include "Solver.h"
#include "PuzzleGenerator.h"

int main() {
    PuzzleGenerator generator;

    // Generate and solve 5 normal puzzles
    for (int i = 1; i <= 5; i++) {
        int requestedDifficulty;

        if (i == 1 || i == 2) {
            requestedDifficulty = 1; // Easy
        } else if (i == 3 || i == 4) {
            requestedDifficulty = 2; // Medium
        } else {
            requestedDifficulty = 3; // Hard
        }

        SudokuBoard puzzle = generator.generatePuzzle(requestedDifficulty);
        std::string label = generator.classifyPuzzle(puzzle);

        std::cout << "\n=====================================\n";
        std::cout << "Generated Puzzle #" << i << "\n";
        std::cout << "Label: " << label << "\n";
        std::cout << "=====================================\n";

        puzzle.printBoard();

        SudokuBoard solvedBoard = puzzle;
        Solver solver;

        auto start = std::chrono::high_resolution_clock::now();
        bool solved = solver.solve(solvedBoard);
        auto end = std::chrono::high_resolution_clock::now();

        if (solved) {
            std::cout << "\nSolved Version:\n";
            solvedBoard.printBoard();
        } else {
            std::cout << "\nThis puzzle is unsolvable.\n";
        }

        std::cout << "\nStats:\n";
        std::cout << "Recursive Calls: " << solver.recursiveCalls << "\n";
        std::cout << "Backtracks: " << solver.backtracks << "\n";
        std::cout << "Time (ms): "
                  << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
                  << "\n";
    }

    // Extra unsolvable puzzle demo
    std::cout << "\n=====================================\n";
    std::cout << "Unsolvable Puzzle Demo\n";
    std::cout << "=====================================\n";

    SudokuBoard badPuzzle = generator.generatePuzzle(2);
    badPuzzle = generator.makeUnsolvable(badPuzzle);

    std::cout << "Label: Unsolvable\n";
    badPuzzle.printBoard();

SudokuBoard attempted = badPuzzle;
Solver badSolver;

auto badStart = std::chrono::high_resolution_clock::now();
bool validStart = badSolver.isValidBoard(attempted);
bool solvedBad = false;

if (validStart) {
    solvedBad = badSolver.solve(attempted);
}

auto badEnd = std::chrono::high_resolution_clock::now();

  if (!validStart) {
    std::cout << "\nSolver correctly rejected the puzzle because the starting board is invalid.\n";
} else if (solvedBad) {
    std::cout << "\nSolver found a solution:\n";
    attempted.printBoard();
} else {
    std::cout << "\nSolver correctly determined this puzzle is unsolvable.\n";
}
    std::cout << "\nStats:\n";
    std::cout << "Recursive Calls: " << badSolver.recursiveCalls << "\n";
    std::cout << "Backtracks: " << badSolver.backtracks << "\n";
    std::cout << "Time (ms): "
              << std::chrono::duration_cast<std::chrono::milliseconds>(badEnd - badStart).count()
              << "\n";

    return 0;
}