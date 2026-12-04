#include <iostream> // For console output
#include <vector>   // For shift assignments
using namespace std;

string emp[6]   = {"E1", "E2", "E3", "E4", "E5", "E6"};     // 6 employees
string shift[3] = {"Morning", "Afternoon", "Night"};        // 3 shifts (0..2)
int avail[6][3] = {
    {1, 1, 0}, {0, 1, 1}, {1, 0, 1},
    {1, 1, 1}, {0, 1, 1}, {1, 1, 0}
};
int minReq[3] = {2, 2, 2}; // Minimum 2 staff required per shift

// Verify minimum staffing counts across all 3 shifts
bool meetsMinStaff(vector<int>& assign) {
    int cnt[3] = {0, 0, 0};
    for (int i = 0; i < 6; i++) cnt[assign[i]]++;
    if (cnt[0] < minReq[0] || cnt[1] < minReq[1] || cnt[2] < minReq[2]) return false;
    return true;
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(vector<int>& assign) {
    int i = 0; // Employee index
    while (i >= 0 && i < 6) {
        bool placed = false;
        for (int s = assign[i] + 1; s < 3; s++) { // Try next shift 0..2
            if (avail[i][s] == 1) {               // Check availability
                assign[i] = s;
                if (i == 5 && !meetsMinStaff(assign)) continue; // Final staffing check
                placed = true;
                break;
            }
        }
        if (placed) i++;
        else { assign[i] = -1; i--; } // Backtrack
    }
    return i == 6;
}

int main() {
    vector<int> assign(6, -1);
    if (solveCSP(assign)) {
        cout << "Hospital Shift Schedule (Iterative CSP):\n";
        for (int i = 0; i < 6; i++) {
            cout << emp[i] << " -> " << shift[assign[i]] << "\n";
        }
    } else cout << "No valid schedule!\n";
    return 0; // End program
}
