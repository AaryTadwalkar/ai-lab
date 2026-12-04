#include <iostream>  // For console output
#include <vector>    // For job sequences
#include <algorithm> // For max()
#include <random>    // For lottery
using namespace std;

mt19937 gen(random_device{}());
int pt[10][5] = {
    {3,2,4,1,5}, {2,5,3,4,2}, {4,3,2,5,1}, {1,4,5,2,3}, {5,2,1,3,4},
    {3,4,2,3,2}, {2,1,5,4,3}, {4,5,3,1,2}, {3,2,4,5,1}, {2,3,1,4,5}
};
double phero[10][10]; // phero[position][job]

int makespan(vector<int>& seq) {
    int m[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < 10; i++) {
        int job = seq[i];
        m[0] += pt[job][0];
        for (int k = 1; k < 5; k++) m[k] = max(m[k - 1], m[k]) + pt[job][k];
    }
    return m[4];
}

vector<int> antSeq() {
    vector<int> seq, avail = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int pos = 0; pos < 10; pos++) {
        vector<double> scores;
        for (int i = 0; i < avail.size(); i++) {
            int j = avail[i];
            scores.push_back(phero[pos][j] / (pt[j][0] + pt[j][1]));
        }
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int pick = lottery(gen);
        seq.push_back(avail[pick]);
        avail.erase(avail.begin() + pick);
    }
    return seq;
}

void evaporate() {
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++) phero[i][j] *= 0.5;
}

void deposit(vector<int>& seq, double amt) {
    for (int pos = 0; pos < 10; pos++) phero[pos][seq[pos]] += amt;
}

void runACO(int iterations) {
    vector<int> bestS;
    int bestM = 1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<int>> ants(4);
        int ms[4];
        for (int a = 0; a < 4; a++) {
            ants[a] = antSeq();
            ms[a] = makespan(ants[a]);
            if (ms[a] < bestM) { bestM = ms[a]; bestS = ants[a]; }
        }
        evaporate();
        for (int a = 0; a < 4; a++) deposit(ants[a], 100.0 / ms[a]);
    }
    cout << "ACO Optimal Job Sequence: ";
    for (int i = 0; i < 10; i++) cout << "J" << bestS[i] + 1 << " -> ";
    cout << "DONE (Min Makespan: " << bestM << ")\n";
}

int main() {
    for (int i = 0; i < 10; i++) for (int j = 0; j < 10; j++) phero[i][j] = 1.0;
    runACO(20); // Run ACO
    return 0; // End program
}
