#include <iostream> // For console output
#include <vector>   // For eligible pairs and assignments
using namespace std;

string proj[3] = {"AI_Chatbot", "Web_Portal", "Data_Pipeline"}; // 3 projects
int req1[3] = {0, 1, 0}; // Skill 1 needed (0=AI, 1=Web, 2=DB)
int req2[3] = {1, 2, 2}; // Skill 2 needed

string stud[6] = {"S1", "S2", "S3", "S4", "S5", "S6"}; // 6 students
int skill[6]   = {0, 1, 1, 2, 0, 2};                   // Each student's skill

// Build domain of eligible student pairs for each project p
vector<vector<pair<int, int>>> buildDomains() {
    vector<vector<pair<int, int>>> dom(3);
    for (int p = 0; p < 3; p++) {
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 6; j++) {
                if (i != j && skill[i] == req1[p] && skill[j] == req2[p]) {
                    dom[p].push_back({i, j}); // Valid pair for project p
                }
            }
        }
    }
    return dom;
}

// Ensure neither student in pair (s1, s2) is already used in an earlier project
bool isSafe(int p, int s1, int s2, vector<int>& pick, vector<vector<pair<int, int>>>& dom) {
    for (int prev = 0; prev < p; prev++) {
        int a = dom[prev][pick[prev]].first;
        int b = dom[prev][pick[prev]].second;
        if (s1 == a || s1 == b || s2 == a || s2 == b) return false; // Duplicate student
    }
    return true;
}

// Iterative CSP backtracking solver (no recursion)
bool solveCSP(vector<int>& pick, vector<vector<pair<int, int>>>& dom) {
    int p = 0;
    while (p >= 0 && p < 3) {
        bool placed = false;
        for (int idx = pick[p] + 1; idx < dom[p].size(); idx++) {
            int s1 = dom[p][idx].first;
            int s2 = dom[p][idx].second;
            if (isSafe(p, s1, s2, pick, dom)) {
                pick[p] = idx;
                placed = true;
                break;
            }
        }
        if (placed) p++;
        else { pick[p] = -1; p--; } // Backtrack
    }
    return p == 3;
}

int main() {
    vector<vector<pair<int, int>>> dom = buildDomains(); // Eligible groups per project
    vector<int> pick(3, -1);                             // Chosen domain index per project

    if (solveCSP(pick, dom)) {
        cout << "Student Project Group Allocation (Iterative CSP):\n";
        for (int p = 0; p < 3; p++) {
            int s1 = dom[p][pick[p]].first;
            int s2 = dom[p][pick[p]].second;
            cout << proj[p] << " -> {" << stud[s1] << ", " << stud[s2] << "}\n";
        }
    } else cout << "No valid group allocation!\n";
    return 0; // End program
}
