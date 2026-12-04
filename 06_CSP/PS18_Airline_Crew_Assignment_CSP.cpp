#include <iostream> // For console output
#include <vector>   // For assignments
using namespace std;

string flights[4] = {"FL101", "FL102", "FL103", "FL104"};
string crews[4]   = {"CrewA", "CrewB", "CrewC", "CrewD"};
int fStart[4] = {8, 9, 13, 14}; // Flight start hours
int fDur[4]   = {3, 4, 3, 4};   // Flight durations
int maxDuty[4]= {8, 8, 6, 8};   // Max duty hours per crew
int qual[4][4] = {
    {1, 1, 1, 0}, {1, 1, 0, 1}, {0, 1, 1, 1}, {1, 0, 1, 1}
};

// Check if two flights overlap in time
bool overlaps(int f1, int f2) {
    return fStart[f1] < fStart[f2] + fDur[f2] && fStart[f2] < fStart[f1] + fDur[f1];
}

// Check qualification, overlap, and duty-hour constraints for crew c on flight f
bool isSafe(int f, int c, vector<int>& assign) {
    if (qual[c][f] == 0) return false; // Crew not qualified
    int duty = fDur[f];
    for (int prev = 0; prev < f; prev++) {
        if (assign[prev] == c) {
            if (overlaps(prev, f)) return false; // Overlapping flights
            duty += fDur[prev];                  // Accumulate duty hours
        }
    }
    if (duty > maxDuty[c]) return false; // Exceeds duty limit
    return true;
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(vector<int>& assign) {
    int f = 0; // Flight index
    while (f >= 0 && f < 4) {
        bool placed = false;
        for (int c = assign[f] + 1; c < 4; c++) { // Try next crew 0..3
            if (isSafe(f, c, assign)) {
                assign[f] = c;
                placed = true;
                break;
            }
        }
        if (placed) f++;
        else { assign[f] = -1; f--; } // Backtrack
    }
    return f == 4;
}

int main() {
    vector<int> assign(4, -1);
    if (solveCSP(assign)) {
        cout << "Airline Crew Assignment (Iterative CSP):\n";
        for (int i = 0; i < 4; i++) {
            cout << flights[i] << " (" << fStart[i] << ":00-" << fStart[i] + fDur[i]
                 << ":00) -> " << crews[assign[i]] << "\n";
        }
    } else cout << "No valid crew assignment!\n";
    return 0; // End program
}
