#include "ConstraintGraph.h"
#include <set>

std::vector<int> ConstraintGraph::getPeers(int cellIndex) {
    std::set<int> peers;

    int row = cellIndex / 9;
    int col = cellIndex % 9;

    for (int i = 0; i < 9; i++) {
        peers.insert(row * 9 + i);
        peers.insert(i * 9 + col);
    }

    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            peers.insert((startRow + i) * 9 + (startCol + j));

    peers.erase(cellIndex);

    return std::vector<int>(peers.begin(), peers.end());
}