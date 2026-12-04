#include <iostream> // For console output
#include <vector>   // For pipeline edges
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
int pipeCost[6][6] = {
    {0,10,15,25,30,20}, {10,0,12,18,22,16}, {15,12,0,14,19,21},
    {25,18,14,0,11,17}, {30,22,19,11,0,13}, {20,16,21,17,13,0}
};
double phero[6][6];

vector<pair<int, int>> buildNetwork(int& totalCost) {
    bool inNet[6] = {true, false, false, false, false, false};
    vector<pair<int, int>> edges;
    totalCost = 0;
    for (int step = 0; step < 5; step++) {
        vector<pair<int, int>> cands;
        vector<double> scores;
        for (int u = 0; u < 6; u++) {
            if (!inNet[u]) continue;
            for (int v = 0; v < 6; v++) {
                if (!inNet[v]) {
                    cands.push_back({u, v});
                    scores.push_back(phero[u][v] / pipeCost[u][v]);
                }
            }
        }
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int pick = lottery(gen);
        int u = cands[pick].first, v = cands[pick].second;
        inNet[v] = true;
        edges.push_back({u, v});
        totalCost += pipeCost[u][v];
    }
    return edges;
}

void evaporate() {
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 6; j++) phero[i][j] *= 0.5;
}

void deposit(vector<pair<int, int>>& edges, double amt) {
    for (int i = 0; i < edges.size(); i++) phero[edges[i].first][edges[i].second] += amt;
}

void runACO(int iterations) {
    vector<pair<int, int>> bestNet;
    int bestCost = 1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<pair<int, int>>> ants(4);
        int cs[4];
        for (int a = 0; a < 4; a++) {
            ants[a] = buildNetwork(cs[a]);
            if (cs[a] < bestCost) { bestCost = cs[a]; bestNet = ants[a]; }
        }
        evaporate();
        for (int a = 0; a < 4; a++) deposit(ants[a], 100.0 / cs[a]);
    }
    cout << "ACO Water Pipeline Network (Total Cost: " << bestCost << "):\n";
    for (int i = 0; i < bestNet.size(); i++) {
        int u = bestNet[i].first, v = bestNet[i].second;
        cout << "  Pipe: Node " << u << " <-> Node " << v << " (Cost: " << pipeCost[u][v] << ")\n";
    }
}

int main() {
    for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) phero[i][j] = 1.0;
    runACO(20); // Run ACO
    return 0; // End program
}
