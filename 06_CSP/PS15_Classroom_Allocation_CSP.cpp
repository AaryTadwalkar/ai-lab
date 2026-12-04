#include <iostream> // For console output
#include <vector>   // For allocation array
using namespace std;

string course[6] = {"AI", "CN", "DBMS", "OS", "ML", "SE"}; // 6 courses
int strength[6]  = {55, 40, 70, 35, 50, 30};               // Student counts
int cap[5]       = {60, 45, 80, 40, 55};                   // 5 classroom capacities

// Check if room r fits course c and is not already assigned to another course
bool isSafe(int c, int r, vector<int>& assign) {
    if (cap[r] < strength[c]) return false; // Insufficient capacity
    for (int prev = 0; prev < c; prev++) {
        if (assign[prev] == r) return false; // Room already booked
    }
    return true; // Valid room
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(int nCourses, vector<int>& assign) {
    int i = 0; // Current course index
    while (i >= 0 && i < nCourses) {
        bool placed = false;
        for (int r = assign[i] + 1; r < 5; r++) { // Try next classroom (0..4)
            if (isSafe(i, r, assign)) {
                assign[i] = r; // Allocate room r
                placed = true;
                break;
            }
        }
        if (placed) i++;
        else { assign[i] = -1; i--; } // Backtrack
    }
    return i == nCourses;
}

void printAllocation(int nCourses, vector<int>& assign) {
    for (int i = 0; i < nCourses; i++) {
        int r = assign[i];
        cout << course[i] << " (" << strength[i] << " students) -> Room "
             << r + 1 << " (Cap: " << cap[r] << ")\n";
    }
}

int main() {
    vector<int> assign6(6, -1);
    cout << "Checking 6 simultaneous courses in 5 rooms:\n";
    if (solveCSP(6, assign6)) {
        printAllocation(6, assign6);
    } else {
        cout << "Infeasible for all 6 simultaneously (only 5 rooms exist).\n";
        cout << "Valid CSP Allocation for first 5 courses:\n";
        vector<int> assign5(5, -1);
        solveCSP(5, assign5);
        printAllocation(5, assign5);
    }
    return 0; // End program
}
