#include <iostream> // For console output
#include <vector>   // For adjacency list and colors
using namespace std;

string states[7] = {"S1", "S2", "S3", "S4", "S5", "S6", "S7"}; // 7 states
string colors[4] = {"Red", "Green", "Blue", "Yellow"};        // 4 colors
vector<vector<int>> adj = {
    {1, 2}, {0, 2, 3}, {0, 1, 3, 4}, {1, 2, 4, 5},
    {2, 3, 5, 6}, {3, 4, 6}, {4, 5}
};

// Check no neighboring state has color c
bool isSafe(int u, int c, vector<int>& colorOf) {
    for (int i = 0; i < adj[u].size(); i++) {
        int neighbor = adj[u][i];
        if (colorOf[neighbor] == c) return false; // Adjacent conflict
    }
    return true;
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(vector<int>& colorOf) {
    int i = 0; // State index
    while (i >= 0 && i < 7) {
        bool placed = false;
        for (int c = colorOf[i] + 1; c < 4; c++) { // Try next color 0..3
            if (isSafe(i, c, colorOf)) {
                colorOf[i] = c; // Assign color
                placed = true;
                break;
            }
        }
        if (placed) i++;
        else { colorOf[i] = -1; i--; } // Backtrack
    }
    return i == 7;
}

int main() {
    vector<int> colorOf(7, -1);
    if (solveCSP(colorOf)) {
        cout << "Map Coloring Solution (7 States, 4 Colors):\n";
        for (int i = 0; i < 7; i++) {
            cout << states[i] << " -> " << colors[colorOf[i]] << "\n";
        }
    } else cout << "No valid coloring!\n";
    return 0; // End program
}
