#include "SudokuBoard.h"
#include "Solver.h"
#include "ConstraintGraph.h"

#include <iostream>
#include <vector>
#include <string>
#include <set>


void testConstraintGraph() {
    ConstraintGraph g;

    
    const auto& peers = g.getPeers(0);
    std::set<int> unique(peers.begin(), peers.end());

    std::cout << "\n[Graph Test] Cell 0 peer count (unique): " << unique.size() << "\n";
    std::cout << "Expected: 20\n";

    if (unique.size() == 20) std::cout << "Status: PASS\n";
    else std::cout << "Status: FAIL\n";
}

// convert 81 char puzzle to a string 9x9 grid 
std::vector<std::vector<int>> stringToBoard(const std::string& s) {
    std::vector<std::vector<int>> b(9, std::vector<int>(9, 0));
    for (int i = 0; i < 81; i++) {
        char ch = s[i];
        b[i / 9][i % 9] = ch - '0'; 
    }
    return b;
}


struct TestCase {
    int number;
    std::string description;
    std::string puzzle81;
    bool expectSolution; 
};

int main() {
// 81 characters puzzles that change into 9x9 grids.
    std::vector<TestCase> tests = {
        {1, "Baseline solvable puzzle",
         "530070000600195000098000060800060003400803001700020006060000280000419005000080079",
         true},

        {2, "Already solved puzzle",
         "534678912672195348198342567859761423426853791713924856961537284287419635345286179",
         true},

        {8, "Medium puzzle",
         "000000907000420180000705026100904000050000040000507009920108000034059000507000000",
         true},

        {11, "Hard puzzle",
         "100007090030020008009600500005300900010080002600004000300000010040000007007000300",
         true},

        {21, "Invalid column duplicate",
         "530070000600195000098000060800060003400803001700020006060000280000419005000080059",
         false}
    };

    int passed = 0;

    for (const auto& t : tests) {

        std::cout << "\n====================================\n";
        std::cout << "Test " << t.number << ": " << t.description << "\n";

        SudokuBoard board;
        board.loadBoard(stringToBoard(t.puzzle81));

        std::cout << "\nOriginal Board:\n";
        board.printBoard();

        Solver solver(board);
        bool solved = solver.solve();

        std::cout << "\nExpected: "
                  << (t.expectSolution ? "SOLVES" : "NO SOLUTION") << "\n";

        std::cout << "Actual:   "
                  << (solved ? "SOLVES" : "NO SOLUTION") << "\n";

        if (solved) {
            std::cout << "\nSolved Board:\n";
            board.printBoard();
        } else {
            std::cout << "\nNo solution found.\n";
        }

        bool ok = (solved == t.expectSolution);

        std::cout << "\nStatus: " << (ok ? "PASS" : "FAIL") << "\n";

        if (ok) passed++;
    }

    std::cout << "\n====================================\n";
    std::cout << "TOTAL PASSED: " << passed << "/" << tests.size() << "\n";

    return 0;
}