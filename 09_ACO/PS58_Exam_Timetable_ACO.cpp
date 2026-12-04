#include <iostream> // For console output
#include <vector>   // For timetables
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
int confA[6] = {0, 0, 1, 2, 3, 4}; // 6 conflicting subject pairs
int confB[6] = {1, 2, 3, 4, 5, 5};
double phero[6][4];                // [subject][slot 0..3]

int countConflicts(vector<int>& tt) {
    int c = 0;
    for (int i = 0; i < 6; i++) if (tt[confA[i]] == tt[confB[i]]) c++;
    return c;
}

vector<int> antTimetable() {
    vector<int> tt(6, 0);
    for (int subj = 0; subj < 6; subj++) {
        vector<double> scores(phero[subj], phero[subj] + 4);
        discrete_distribution<> lottery(scores.begin(), scores.end());
        tt[subj] = lottery(gen);
    }
    return tt;
}

void evaporate() {
    for (int i = 0; i < 6; i++)
        for (int s = 0; s < 4; s++) phero[i][s] *= 0.5;
}

void deposit(vector<int>& tt, int conflicts) {
    double dep = 10.0 / (conflicts + 1.0);
    for (int subj = 0; subj < 6; subj++) phero[subj][tt[subj]] += dep;
}

void runACO(int iterations) {
    vector<int> bestTT(6, 0);
    int bestConf = 1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<int>> ants(6);
        int confs[6];
        for (int a = 0; a < 6; a++) {
            ants[a] = antTimetable();
            confs[a] = countConflicts(ants[a]);
            if (confs[a] < bestConf) { bestConf = confs[a]; bestTT = ants[a]; }
        }
        evaporate();
        for (int a = 0; a < 6; a++) deposit(ants[a], confs[a]);
    }
    cout << "ACO Exam Timetable (Conflicts: " << bestConf << "):\n";
    for (int i = 0; i < 6; i++) cout << "Subject " << i + 1 << " -> Slot " << bestTT[i] + 1 << "\n";
}

int main() {
    for (int i = 0; i < 6; i++) for (int s = 0; s < 4; s++) phero[i][s] = 1.0;
    runACO(20); // Run ACO
    return 0; // End program
}
