#include <iostream> // For console output
#include <vector>   // For path cells
#include <cmath>    // For abs() Manhattan heuristic
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
int N = 5;
int grid[5][5] = {
    {0,0,1,0,0}, {0,1,1,0,1}, {0,0,0,0,0}, {1,1,0,1,0}, {0,0,0,0,0}
};
double phero[5][5];
int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

vector<pair<int, int>> antWalk() {
    vector<pair<int, int>> path = {{0, 0}};
    bool vis[5][5] = {};
    vis[0][0] = true;
    int r = 0, c = 0;
    while (!(r == 4 && c == 4)) {
        vector<pair<int, int>> cands;
        vector<double> scores;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < N && nc >= 0 && nc < N && grid[nr][nc] == 0 && !vis[nr][nc]) {
                double h = 1.0 / (abs(nr - 4) + abs(nc - 4) + 1.0);
                cands.push_back({nr, nc});
                scores.push_back(phero[nr][nc] * h);
            }
        }
        if (cands.empty()) return {};
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int pick = lottery(gen);
        r = cands[pick].first;
        c = cands[pick].second;
        vis[r][c] = true;
        path.push_back({r, c});
    }
    return path;
}

void evaporate() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) phero[i][j] *= 0.5;
}

void deposit(vector<pair<int, int>>& path) {
    double amt = 20.0 / path.size();
    for (int i = 0; i < path.size(); i++) phero[path[i].first][path[i].second] += amt;
}

void runACO(int iterations) {
    vector<pair<int, int>> bestP;
    int bestLen = 1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<pair<int, int>>> ants(6);
        for (int a = 0; a < 6; a++) {
            ants[a] = antWalk();
            if (!ants[a].empty() && (int)ants[a].size() < bestLen) {
                bestLen = ants[a].size();
                bestP = ants[a];
            }
        }
        evaporate();
        for (int a = 0; a < 6; a++) if (!ants[a].empty()) deposit(ants[a]);
    }
    char out[5][5];
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) out[i][j] = grid[i][j] ? '#' : '.';
    for (int i = 0; i < bestP.size(); i++) out[bestP[i].first][bestP[i].second] = '*';
    out[0][0] = 'S'; out[4][4] = 'G';
    cout << "ACO Warehouse Grid Path (Steps: " << bestLen - 1 << "):\n";
    for (int i = 0; i < N; i++) { for (int j = 0; j < N; j++) cout << out[i][j] << " "; cout << "\n"; }
}

int main() {
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) phero[i][j] = 1.0;
    runACO(25); // Run ACO
    return 0; // End program
}
