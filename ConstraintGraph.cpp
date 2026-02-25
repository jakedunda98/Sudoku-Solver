#include "ConstraintGraph.h"

ConstraintGraph::ConstraintGraph() {
    adjacencyList.resize(81);

    for (int cell = 0; cell < 81; cell++) {
        int row = cell / 9;
        int col = cell % 9;

        for (int i = 0; i < 9; i++) {
            if (i != col)
                adjacencyList[cell].push_back(row * 9 + i);
            if (i != row)
                adjacencyList[cell].push_back(i * 9 + col);
        }

        int startRow = row - row % 3;
        int startCol = col - col % 3;

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                int peer = (startRow + i) * 9 + (startCol + j);
                if (peer != cell)
                    adjacencyList[cell].push_back(peer);
            }
    }
}

const std::vector<int>& ConstraintGraph::getPeers(int cell) const {
    return adjacencyList[cell];
}
bool ConstraintGraph::isSafePlacement(const SudokuBoard& board, int row, int col, int num) const {
    int cell = row * 9 + col;

    // Check all peer cells (same row/col/box) for conflicts
    for (int peer : adjacencyList[cell]) {
        int pr = peer / 9;
        int pc = peer % 9;

        if (board.getValue(pr, pc) == num) {
            return false;
        }
    }
    return true;
}