#include <iostream>  // For console output
#include <vector>    // For grid and adjacency list
#include <queue>     // For priority_queue
#include <algorithm> // For reverse()
#include <cmath>     // For abs() Manhattan distance
using namespace std;

int R = 6, C = 6; // 6x6 warehouse grid

// Build graph and Manhattan heuristic from 6x6 grid (0=free, 1=obstacle)
void buildGridGraph(vector<string>& grid, int gr, int gc,
                    vector<vector<pair<int, int>>>& adj, vector<int>& h) {
    int dr[] = {0, 1, 0, -1}; // Right, Down, Left, Up
    int dc[] = {1, 0, -1, 0};

    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            int id = r * C + c;
            h[id] = abs(r - gr) + abs(c - gc); // Manhattan distance
            if (grid[r][c] == '1') continue;   // Skip obstacle

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] != '1') {
                    adj[id].push_back({nr * C + nc, 1}); // Free move cost = 1
                }
            }
        }
    }
}

// Core A* Search engine
void aStar(int start, int target, vector<vector<pair<int, int>>>& adj,
           vector<int>& h, vector<string> grid) {
    int n = adj.size();
    vector<int> g(n, 1e9);
    vector<int> parent(n, -1);
    vector<bool> closed(n, false);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    int count = 0;

    g[start] = 0;
    pq.push({h[start], start});

    cout << "--- A* Search (6x6 Warehouse) ---\nSelected: ";
    while (!pq.empty()) {
        int curr = pq.top().second;
        pq.pop();

        if (closed[curr]) continue;
        closed[curr] = true;
        count++;
        cout << "(" << curr/C+1 << "," << curr%C+1 << ") -> ";

        if (curr == target) break;

        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i].first;
            int cost = adj[curr][i].second;
            if (g[curr] + cost < g[next]) {
                g[next] = g[curr] + cost;
                parent[next] = curr;
                int f = g[next] + h[next]; // f = g + h
                pq.push({f, next});
            }
        }
    }

    if (g[target] == 1e9) { cout << "\nNo path found!\n"; return; }

    vector<int> route;
    for (int v = target; v != -1; v = parent[v]) {
        route.push_back(v);
        if (v != start && v != target) grid[v / C][v % C] = '*';
    }
    reverse(route.begin(), route.end());

    cout << "\nRoute: ";
    for (int i = 0; i < route.size(); i++) cout << "(" << route[i]/C+1 << "," << route[i]%C+1 << ") -> ";
    cout << "Done\nPath Cost: " << g[target] << "\nNodes Selected: " << count << "\n\nGrid:\n";
    for (int r = 0; r < R; r++) cout << grid[r] << "\n";
}

int main() {
    vector<string> grid = {
        "S00100",
        "010100",
        "010001",
        "000100",
        "110000",
        "00010G"
    };
    int sr = 0, sc = 0, gr = 5, gc = 5;

    vector<vector<pair<int, int>>> adj(R * C);
    vector<int> h(R * C);

    buildGridGraph(grid, gr, gc, adj, h);          // Build 6x6 graph
    aStar(sr * C + sc, gr * C + gc, adj, h, grid); // Run A* Search
    return 0; // End program
}
