#include <iostream> // For console output
#include <vector>   // For assignments
using namespace std;

string course[5]  = {"AI", "CN", "DBMS", "OS", "ML"};
string faculty[5] = {"Faculty A", "Faculty B", "Faculty A", "Faculty C", "Faculty B"};
string group[5]   = {"Group 1",   "Group 1",   "Group 2",   "Group 2",   "Group 3"};
int SLOTS = 4, ROOMS = 3; // Domain: 4 slots x 3 rooms = 12 (slot, room) pairs

// Check faculty, student group, and classroom conflicts for pair val = slot*3 + room
bool isSafe(int c, int val, vector<int>& assign) {
    int s = val / ROOMS; // Time slot (0..3)
    int r = val % ROOMS; // Classroom (0..2)
    for (int prev = 0; prev < c; prev++) {
        int ps = assign[prev] / ROOMS;
        int pr = assign[prev] % ROOMS;
        if (ps == s) {
            if (faculty[prev] == faculty[c]) return false; // Faculty clash
            if (group[prev] == group[c]) return false;     // Group clash
            if (pr == r) return false;                     // Room clash
        }
    }
    return true;
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(vector<int>& assign) {
    int totalChoices = SLOTS * ROOMS; // 12 (slot, room) combinations
    int c = 0;
    while (c >= 0 && c < 5) {
        bool placed = false;
        for (int val = assign[c] + 1; val < totalChoices; val++) {
            if (isSafe(c, val, assign)) {
                assign[c] = val;
                placed = true;
                break;
            }
        }
        if (placed) c++;
        else { assign[c] = -1; c--; } // Backtrack
    }
    return c == 5;
}

int main() {
    vector<int> assign(5, -1);
    if (solveCSP(assign)) {
        cout << "College Timetable (Iterative CSP):\n";
        for (int i = 0; i < 5; i++) {
            int s = assign[i] / ROOMS + 1;
            int r = assign[i] % ROOMS + 1;
            cout << course[i] << " (" << faculty[i] << ", " << group[i]
                 << ") -> Slot " << s << ", Room " << r << "\n";
        }
    } else cout << "No valid timetable!\n";
    return 0; // End program
}
