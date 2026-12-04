#include <iostream> // For console output
#include <vector>   // For network links & paths
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
int linkCost[10][10];
double phero[10][10];

vector<int> antPath(int& cost) {
    vector<int> path = {0};
    int curr = 0;
    cost = 0;
    while (curr != 9) {
        vector<int> cands;
        vector<double> scores;
        for (int nxt = curr + 1; nxt < 10; nxt++) {
            cands.push_back(nxt);
            scores.push_back(phero[curr][nxt] / linkCost[curr][nxt]);
        }
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int nxt = cands[lottery(gen)];
        cost += linkCost[curr][nxt];
        path.push_back(nxt);
        curr = nxt;
    }
    return path;
}

void evaporate() {
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++) phero[i][j] *= 0.5;
}

void deposit(vector<int>& path, double amt) {
    for (int k = 0; k + 1 < path.size(); k++) phero[path[k]][path[k + 1]] += amt;
}

void runACO(int iterations) {
    vector<int> bestP;
    int bestC = 1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<int>> paths(4);
        int costs[4];
        for (int a = 0; a < 4; a++) {
            paths[a] = antPath(costs[a]);
            if (costs[a] < bestC) { bestC = costs[a]; bestP = paths[a]; }
        }
        evaporate();
        for (int a = 0; a < 4; a++) deposit(paths[a], 100.0 / costs[a]);
    }
    cout << "ACO Optimal Network Route: ";
    for (int i = 0; i < bestP.size(); i++) cout << "R" << bestP[i] << " -> ";
    cout << "END (Min Cost: " << bestC << ")\n";
}

int main() {
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++) {
            linkCost[i][j] = (i == j) ? 0 : 5 + ((i * 3 + j * 5) % 20);
            phero[i][j] = 1.0;
        }
    runACO(20); // Run ACO
    return 0; // End program
}
