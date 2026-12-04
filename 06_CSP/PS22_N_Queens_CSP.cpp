#include <iostream> // For console output
#include <vector>   // For queen column positions
#include <cmath>    // For abs() diagonal check
using namespace std;

// Check if placing a queen at (row, col) conflicts with any earlier row
bool isSafe(int row, int col, vector<int>& colOf) {
    for (int r = 0; r < row; r++) {
        if (colOf[r] == col) return false;                    // Same column
        if (abs(colOf[r] - col) == abs(r - row)) return false;// Same diagonal
    }
    return true;
}

// Iterative CSP backtracking solver for N-Queens (no recursion)
bool solveNQueens(int N, vector<int>& colOf) {
    int row = 0; // Start from row 0
    while (row >= 0 && row < N) {
        bool placed = false;
        for (int col = colOf[row] + 1; col < N; col++) { // Try next column
            if (isSafe(row, col, colOf)) {
                colOf[row] = col; // Place queen
                placed = true;
                break;
            }
        }
        if (placed) row++;               // Advance to next row
        else { colOf[row] = -1; row--; } // Backtrack to previous row
    }
    return row == N;
}

void printBoard(int N, vector<int>& colOf) {
    cout << N << "-Queens Solution (Iterative CSP):\n";
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (colOf[r] == c) cout << "Q ";
            else cout << ". ";
        }
        cout << "\n";
    }
}

int main() {
    int N = 4; // Board size (change to 8 for 8-Queens)
    vector<int> colOf(N, -1);

    if (solveNQueens(N, colOf)) printBoard(N, colOf);
    else cout << "No solution!\n";
    return 0; // End program
}
