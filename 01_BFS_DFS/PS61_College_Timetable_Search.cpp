#include <iostream> // For console output
#include <vector>   // For timetable state
#include <stack>    // For iterative DFS state-space search
using namespace std;

string course[5]  = {"AI", "CN", "DBMS", "OS", "ML"};
string faculty[5] = {"Faculty A", "Faculty B", "Faculty A", "Faculty C", "Faculty B"};
string group[5]   = {"Group 1",   "Group 1",   "Group 2",   "Group 2",   "Group 3"};
int SLOTS = 4, ROOMS = 3; // 4 time slots and 3 classrooms

// Check if assigning (s, r) to course c conflicts with earlier courses
bool isValid(int c, int s, int r, vector<int>& slotOf, vector<int>& roomOf) {
    for (int prev = 0; prev < c; prev++) {
        if (slotOf[prev] == s) { // Same time slot check
            if (faculty[prev] == faculty[c]) return false; // Faculty clash
            if (group[prev] == group[c]) return false;     // Student group clash
            if (roomOf[prev] == r) return false;           // Classroom clash
        }
    }
    return true; // No conflict
}

// Iterative DFS Search (no recursion) using a stack of partial schedules
void searchTimetable() {
    struct State {
        int idx;            // Next course to schedule
        vector<int> slotOf; // Slots assigned so far
        vector<int> roomOf; // Rooms assigned so far
    };

    stack<State> st; // Explicit DFS stack
    State init = {0, vector<int>(5, 0), vector<int>(5, 0)};
    st.push(init); // Push empty timetable

    while (!st.empty()) {
        State curr = st.top(); // Pop top state
        st.pop();

        if (curr.idx == 5) { // Goal reached: all 5 courses scheduled
            cout << "Valid College Timetable (Iterative DFS Search):\n";
            for (int i = 0; i < 5; i++) {
                cout << course[i] << " (" << faculty[i] << ", " << group[i]
                     << ") -> Slot " << curr.slotOf[i] << ", Room " << curr.roomOf[i] << "\n";
            }
            return;
        }

        int c = curr.idx; // Current course index
        for (int s = SLOTS; s >= 1; s--) {     // Try slots 1..4
            for (int r = ROOMS; r >= 1; r--) { // Try rooms 1..3
                if (isValid(c, s, r, curr.slotOf, curr.roomOf)) {
                    State nxt = curr; // Copy state
                    nxt.slotOf[c] = s;
                    nxt.roomOf[c] = r;
                    nxt.idx = c + 1;  // Advance to next course
                    st.push(nxt);     // Push child state onto stack
                }
            }
        }
    }
    cout << "No valid timetable found.\n";
}

int main() {
    searchTimetable(); // Run iterative DFS search for timetable
    return 0; // End program
}
