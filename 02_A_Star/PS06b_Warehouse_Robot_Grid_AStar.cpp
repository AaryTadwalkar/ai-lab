#include <iostream>  // For console output
#include <vector>    // For grid and adjacency list
#include <queue>     // For min-heap priority_queue
#include <algorithm> // For reverse()
#include <cmath>     // For abs() Manhattan distance
using namespace std;

int R = 5, C = 5; // 5x5 warehouse grid dimensions

// Build graph adjacency list and Manhattan heuristic from 2D grid
void buildGridGraph(vector<string>& grid, int gr, int gc,
                    vector<vector<pair<int, int>>>& adj, vector<int>& h) {
    int dr[] = {0, 1, 0, -1}; // Right, Down, Left, Up
    int dc[] = {1, 0, -1, 0};

    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            int id = r * C + c;
            h[id] = abs(r - gr) + abs(c - gc); // Manhattan heuristic
            if (grid[r][c] == '#') continue;   // Skip obstacles

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] != '#') {
                    adj[id].push_back({nr * C + nc, 1}); // Unit cost edge
                }
            }
        }
    }
}

// Core A* Search engine with Open/Closed display
void aStar(int start, int target, vector<vector<pair<int, int>>>& adj,
           vector<int>& h, vector<string> grid) {
    int n = adj.size();
    vector<int> g(n, 1e9);
    vector<int> parent(n, -1);
    vector<bool> closed(n, false);
    vector<bool> inOpen(n, false);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    int iter = 0;

    g[start] = 0;
    pq.push({h[start], start});
    inOpen[start] = true;

    cout << "--- Warehouse Robot A* Search ---\n";
    while (!pq.empty()) {
        int curr = pq.top().second;
        pq.pop();

        if (closed[curr]) continue;
        inOpen[curr] = false;
        closed[curr] = true;
        iter++;

        if (curr != target) {
            for (int i = 0; i < adj[curr].size(); i++) {
                int next = adj[curr][i].first;
                int cost = adj[curr][i].second;

                if (!closed[next] && g[curr] + cost < g[next]) {
                    g[next] = g[curr] + cost;
                    parent[next] = curr;
                    int f = g[next] + h[next]; // f = g + h
                    pq.push({f, next});
                    inOpen[next] = true;
                }
            }
        }

        // Show Open and Closed cell coordinates
        cout << "Iter " << iter << " (" << curr/C+1 << "," << curr%C+1 << ") | Open: ";
        for (int i = 0; i < n; i++) if (inOpen[i]) cout << "(" << i/C+1 << "," << i%C+1 << ") ";
        cout << "| Closed count: " << iter << "\n";

        if (curr == target) break;
    }

    // Reconstruct path and mark '*' on visual grid
    vector<int> route;
    for (int v = target; v != -1; v = parent[v]) {
        route.push_back(v);
        if (v != start && v != target) grid[v / C][v % C] = '*';
    }
    reverse(route.begin(), route.end());

    cout << "\nOptimal Path Grid (Cost: " << g[target] << "):\n";
    for (int r = 0; r < R; r++) cout << grid[r] << "\n";
}

int main() {
    vector<string> grid = {
        "S...#",
        "##..#",
        "...#.",
        ".#...",
        "....G"
    };
    int sr = 0, sc = 0, gr = 4, gc = 4;

    vector<vector<pair<int, int>>> adj(R * C);
    vector<int> h(R * C);

    buildGridGraph(grid, gr, gc, adj, h);                 // Convert grid to graph
    aStar(sr * C + sc, gr * C + gc, adj, h, grid);        // Run A* Search
    return 0; // End program
}
