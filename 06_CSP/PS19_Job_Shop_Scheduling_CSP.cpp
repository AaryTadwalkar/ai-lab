#include <iostream> // For console output
#include <vector>   // For start times
using namespace std;

string opName[4] = {"J1-Op1", "J1-Op2", "J2-Op1", "J2-Op2"};
int mach[4] = {1, 2, 1, 2};   // Required machine per operation
int dur[4]  = {2, 3, 3, 2};   // Processing time
int prec[4] = {-1, 0, -1, 2}; // Preceding operation (-1 = none)

// Check precedence and machine non-overlap at start time t
bool isSafe(int op, int t, vector<int>& startT) {
    if (prec[op] != -1) {
        int prevEnd = startT[prec[op]] + dur[prec[op]];
        if (t < prevEnd) return false; // Violates job precedence order
    }
    for (int prev = 0; prev < op; prev++) {
        if (mach[prev] == mach[op]) {
            if (t < startT[prev] + dur[prev] && startT[prev] < t + dur[op]) {
                return false; // Same machine overlap
            }
        }
    }
    return true;
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(vector<int>& startT) {
    int op = 0;
    while (op >= 0 && op < 4) {
        bool placed = false;
        for (int t = startT[op] + 1; t <= 10; t++) { // Try start times 0..10
            if (isSafe(op, t, startT)) {
                startT[op] = t;
                placed = true;
                break;
            }
        }
        if (placed) op++;
        else { startT[op] = -1; op--; } // Backtrack
    }
    return op == 4;
}

int main() {
    vector<int> startT(4, -1);
    if (solveCSP(startT)) {
        cout << "Job Shop Schedule (Iterative CSP):\n";
        for (int i = 0; i < 4; i++) {
            cout << opName[i] << " on M" << mach[i]
                 << " -> Start: " << startT[i] << ", End: " << startT[i] + dur[i] << "\n";
        }
    } else cout << "No valid schedule!\n";
    return 0; // End program
}
