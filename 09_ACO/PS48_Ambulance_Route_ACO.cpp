#include <iostream> // For console output
#include <vector>   // For graph and paths
#include <random>   // For lottery selection
using namespace std;

mt19937 gen(random_device{}());
int travelT[5][5] = {
    {0, 4, 6, 0, 0}, {4, 0, 2, 5, 0}, {6, 2, 0, 3, 7}, {0, 5, 3, 0, 3}, {0, 0, 7, 3, 0}
};
double phero[5][5];

vector<int> antPath(int& totalTime) {
    vector<int> path = {0};
    bool vis[5] = {true, false, false, false, false};
    int curr = 0;
    totalTime = 0;
    while (curr != 4) {
        vector<int> cands;
        vector<double> scores;
        for (int nxt = 0; nxt < 5; nxt++) {
            if (!vis[nxt] && travelT[curr][nxt] > 0) {
                cands.push_back(nxt);
                scores.push_back(phero[curr][nxt] / travelT[curr][nxt]);
            }
        }
        if (cands.empty()) { totalTime = 999; return path; }
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int nxt = cands[lottery(gen)];
        totalTime += travelT[curr][nxt];
        vis[nxt] = true;
        path.push_back(nxt);
        curr = nxt;
    }
    return path;
}

void evaporate() {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++) phero[i][j] *= 0.5;
}

void deposit(vector<int>& path, double amt) {
    for (int k = 0; k + 1 < path.size(); k++) {
        phero[path[k]][path[k + 1]] += amt;
    }
}

void runACO(int iterations) {
    vector<int> bestP;
    int bestT = 1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<int>> paths(3);
        int times[3];
        for (int a = 0; a < 3; a++) {
            paths[a] = antPath(times[a]);
            if (times[a] < bestT) { bestT = times[a]; bestP = paths[a]; }
        }
        evaporate();
        for (int a = 0; a < 3; a++) deposit(paths[a], 50.0 / times[a]);
    }
    cout << "Optimized Ambulance Route (ACO): ";
    for (int i = 0; i < bestP.size(); i++) cout << "N" << bestP[i] << " -> ";
    cout << "ARRIVED (Min Time: " << bestT << " mins)\n";
}

int main() {
    for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) phero[i][j] = 1.0;
    runACO(15); // Run ACO
    return 0; // End program
}
