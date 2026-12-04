#include <iostream> // For console output
#include <vector>   // For EV route
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
bool isCharger[6] = {false, false, true, true, false, false}; // Nodes 2 & 3 have chargers
int distM[6][6] = {
    {0, 30, 40, 0,  0,  0}, {30, 0, 20, 35, 0,  0}, {40, 20, 0, 25, 45, 0},
    {0, 35, 25, 0,  30, 50},{0,  0, 45, 30, 0,  25},{0,  0,  0, 50, 25, 0}
};
double phero[6][6];
int MAX_BAT = 60; // Max 60 km battery range

vector<int> antRoute(int& totalDist) {
    vector<int> path = {0};
    bool vis[6] = {true, false, false, false, false, false};
    int curr = 0, bat = MAX_BAT;
    totalDist = 0;
    while (curr != 5) {
        if (isCharger[curr]) bat = MAX_BAT; // Recharge battery
        vector<int> cands;
        vector<double> scores;
        for (int nxt = 0; nxt < 6; nxt++) {
            if (!vis[nxt] && distM[curr][nxt] > 0 && distM[curr][nxt] <= bat) {
                cands.push_back(nxt);
                scores.push_back(phero[curr][nxt] / distM[curr][nxt]);
            }
        }
        if (cands.empty()) { totalDist = 9999; return path; }
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int nxt = cands[lottery(gen)];
        bat -= distM[curr][nxt];
        totalDist += distM[curr][nxt];
        vis[nxt] = true;
        path.push_back(nxt);
        curr = nxt;
    }
    return path;
}

void evaporate() {
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 6; j++) phero[i][j] *= 0.5;
}

void deposit(vector<int>& path, double amt) {
    for (int k = 0; k + 1 < path.size(); k++) phero[path[k]][path[k + 1]] += amt;
}

void runACO(int iterations) {
    vector<int> bestP;
    int bestD = 1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<int>> ants(4);
        int ds[4];
        for (int a = 0; a < 4; a++) {
            ants[a] = antRoute(ds[a]);
            if (ds[a] < bestD) { bestD = ds[a]; bestP = ants[a]; }
        }
        evaporate();
        for (int a = 0; a < 4; a++) if (ds[a] < 9999) deposit(ants[a], 100.0 / ds[a]);
    }
    cout << "ACO Feasible EV Route (Max Battery 60 km): ";
    for (int i = 0; i < bestP.size(); i++) {
        int n = bestP[i];
        cout << "N" << n << (isCharger[n] ? "[Charge]" : "") << " -> ";
    }
    cout << "DEST (Total: " << bestD << " km)\n";
}

int main() {
    for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) phero[i][j] = 1.0;
    runACO(20); // Run ACO
    return 0; // End program
}
