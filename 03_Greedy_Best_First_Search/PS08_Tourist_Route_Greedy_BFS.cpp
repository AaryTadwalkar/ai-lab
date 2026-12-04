#include <iostream>  // For console output
#include <vector>    // For graph and arrays
#include <queue>     // For priority_queue
#include <algorithm> // For reverse()
using namespace std;

vector<string> spot = {"Hotel", "Museum", "Fort", "Lake", "Palace"};

// Greedy Best-First Search: exact same engine as A*, but priority f = h[next] only
void greedyBFS(int start, int target, vector<vector<pair<int, int>>>& adj, vector<int>& h) {
    int n = adj.size();
    vector<int> g(n, 1e9);         // Track road distance for final display
    vector<int> parent(n, -1);     // Parent pointers
    vector<bool> closed(n, false); // Visited/expanded flag

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    int count = 0;

    g[start] = 0;
    pq.push({h[start], start}); // Priority is purely h[start]

    cout << "--- Greedy Best-First Search ---\nSelected: ";
    while (!pq.empty()) {
        int curr = pq.top().second;
        pq.pop();

        if (closed[curr]) continue;
        closed[curr] = true;
        count++;
        cout << spot[curr] << " -> ";

        if (curr == target) break;

        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i].first;
            int cost = adj[curr][i].second;

            if (!closed[next] && g[next] == 1e9) {
                g[next] = g[curr] + cost;
                parent[next] = curr;
                int f = h[next];    // Greedy BFS uses h[next] ONLY (ignores g)
                pq.push({f, next}); // Push into min-heap
            }
        }
    }

    vector<int> route;
    for (int v = target; v != -1; v = parent[v]) route.push_back(v);
    reverse(route.begin(), route.end());

    cout << "\nRoute: ";
    for (int i = 0; i < route.size(); i++) cout << spot[route[i]] << " -> ";
    cout << "Done\nPath Cost: " << g[target] << " km\nNodes Selected: " << count << "\n";
}

int main() {
    int n = 5;
    vector<int> h = {12, 8, 5, 4, 0}; // Heuristic distance to Palace
    vector<vector<pair<int, int>>> adj(n);
    adj[0] = {{1, 5}, {2, 7}};         // Hotel -> Museum(5), Fort(7)
    adj[1] = {{0, 5}, {3, 4}};         // Museum -> Hotel, Lake(4)
    adj[2] = {{0, 7}, {3, 3}, {4, 6}}; // Fort -> Hotel, Lake(3), Palace(6)
    adj[3] = {{1, 4}, {2, 3}, {4, 4}}; // Lake -> Museum, Fort, Palace(4)
    adj[4] = {{2, 6}, {3, 4}};         // Palace -> Fort, Lake

    greedyBFS(0, 4, adj, h); // Hotel (0) -> Palace (4)
    return 0; // End program
}
