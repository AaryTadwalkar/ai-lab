#include <iostream> // For console output
#include <vector>   // For vehicle assignments
using namespace std;

int pkgWeight[10] = {10, 15, 12, 8, 20, 14, 10, 18, 9, 11}; // 10 delivery weights
int locTime[10]   = {0, 0, 1, 1, 0, 1, 0, 1, 0, 1};         // 0=Morning, 1=Afternoon
int vehCap[5]     = {35, 35, 35, 35, 35};                   // 5 vehicle capacities
int vehSlot[5]    = {0, 0, 0, 1, 1};                        // Vehicle time windows

// Check time restriction and capacity constraint for assigning location loc to vehicle v
bool isSafe(int loc, int v, vector<int>& assign) {
    if (vehSlot[v] != locTime[loc]) return false; // Time window mismatch
    int load = pkgWeight[loc];
    for (int prev = 0; prev < loc; prev++) {
        if (assign[prev] == v) load += pkgWeight[prev]; // Sum current load on v
    }
    if (load > vehCap[v]) return false; // Exceeds vehicle capacity
    return true;
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(vector<int>& assign) {
    int loc = 0;
    while (loc >= 0 && loc < 10) {
        bool placed = false;
        for (int v = assign[loc] + 1; v < 5; v++) { // Try next vehicle 0..4
            if (isSafe(loc, v, assign)) {
                assign[loc] = v;
                placed = true;
                break;
            }
        }
        if (placed) loc++;
        else { assign[loc] = -1; loc--; } // Backtrack
    }
    return loc == 10;
}

int main() {
    vector<int> assign(10, -1);
    if (solveCSP(assign)) {
        cout << "Delivery Vehicle Assignment (Iterative CSP):\n";
        for (int i = 0; i < 10; i++) {
            string window = (locTime[i] == 0) ? "Morning" : "Afternoon";
            cout << "Location " << i + 1 << " (Wt:" << pkgWeight[i] << ", "
                 << window << ") -> Vehicle V" << assign[i] + 1 << "\n";
        }
    } else cout << "No valid assignment!\n";
    return 0; // End program
}
