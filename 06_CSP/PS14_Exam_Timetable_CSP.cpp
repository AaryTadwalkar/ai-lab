#include <iostream> // For console output
#include <vector>   // For conflict graph and assignments
using namespace std;

string subj[5] = {"AI", "CN", "DBMS", "OS", "ML"}; // 5 subjects (variables)
int SLOTS = 12; // Domain: 3 days x 4 slots = 12 slots (0..11)
vector<vector<int>> conflict = {
    {1, 2},    // 0: AI conflicts with CN, DBMS
    {0, 3, 4}, // 1: CN conflicts with AI, OS, ML
    {0, 3},    // 2: DBMS conflicts with AI, OS
    {1, 2},    // 3: OS conflicts with CN, DBMS
    {1}        // 4: ML conflicts with CN
};

// Check if slot s does not clash with any conflicting subject
bool isSafe(int u, int s, vector<int>& assign) {
    for (int i = 0; i < conflict[u].size(); i++) {
        int neighbor = conflict[u][i];
        if (assign[neighbor] == s) return false; // Clash found
    }
    return true; // Valid slot
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(vector<int>& assign) {
    int i = 0; // Start at subject 0
    while (i >= 0 && i < 5) {
        bool placed = false;
        for (int s = assign[i] + 1; s < SLOTS; s++) { // Try next slot in domain
            if (isSafe(i, s, assign)) {
                assign[i] = s; // Assign slot
                placed = true;
                break;
            }
        }
        if (placed) {
            i++; // Move forward to next subject
        } else {
            assign[i] = -1; // Reset current subject
            i--;            // Backtrack to previous subject
        }
    }
    return i == 5; // True if all 5 subjects scheduled
}

void printTimetable(vector<int>& assign) {
    cout << "Exam Timetable (3 Days x 4 Slots):\n";
    for (int i = 0; i < 5; i++) {
        int day = assign[i] / 4 + 1;  // Day 1..3
        int slot = assign[i] % 4 + 1; // Slot 1..4
        cout << subj[i] << " -> Day " << day << ", Slot " << slot << "\n";
    }
}

int main() {
    vector<int> assign(5, -1); // -1 means unassigned
    if (solveCSP(assign)) printTimetable(assign);
    else cout << "No valid timetable found!\n";
    return 0; // End program
}
