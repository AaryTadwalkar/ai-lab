#include <iostream>  // For console output
#include <vector>    // For graph and arrays
#include <queue>     // For priority_queue
#include <algorithm> // For reverse()
using namespace std;

vector<string> spot = {"Hotel", "Museum", "Fort", "Lake", "Palace"};

// Print Open and Closed lists
void printOpenClosed(int iter, int curr, vector<bool>& inOpen, vector<bool>& closed) {
    cout << "Iter " << iter << " (" << spot[curr] << ") | Open: { ";
    for (int i = 0; i < spot.size(); i++) if (inOpen[i]) cout << spot[i] << " ";
    cout << "} | Closed: { ";
    for (int i = 0; i < spot.size(); i++) if (closed[i]) cout << spot[i] << " ";
    cout << "}\n";
}

// Core A* Search engine
void aStar(int start, int target, vector<vector<pair<int, int>>>& adj, vector<int>& h) {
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

    cout << "--- Tourist Route A* Search ---\n";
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
        printOpenClosed(iter, curr, inOpen, closed);
        if (curr == target) break;
    }

    vector<int> route;
    for (int v = target; v != -1; v = parent[v]) route.push_back(v);
    reverse(route.begin(), route.end());

    cout << "\nRecommended A* Route: ";
    for (int i = 0; i < route.size(); i++) cout << spot[route[i]] << " -> ";
    cout << "Done\nPath Cost: " << g[target] << " km\n";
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

    aStar(0, 4, adj, h); // Hotel (0) -> Palace (4)
    return 0; // End program
}
