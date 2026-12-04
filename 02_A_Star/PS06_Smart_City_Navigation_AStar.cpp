#include <iostream>  // For console output
#include <vector>    // For graph and arrays
#include <queue>     // For priority_queue
#include <algorithm> // For reverse()
using namespace std;

vector<string> city = {"Home", "Mall", "Park", "Station", "Airport"};

// Print Open and Closed lists
void printOpenClosed(int iter, int curr, vector<bool>& inOpen, vector<bool>& closed) {
    cout << "Iter " << iter << " (" << city[curr] << ") | Open: { ";
    for (int i = 0; i < city.size(); i++) if (inOpen[i]) cout << city[i] << " ";
    cout << "} | Closed: { ";
    for (int i = 0; i < city.size(); i++) if (closed[i]) cout << city[i] << " ";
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

    cout << "--- Smart City A* Navigation ---\n";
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

    cout << "\nOptimal Route: ";
    for (int i = 0; i < route.size(); i++) cout << city[route[i]] << " -> ";
    cout << "Done\nPath Cost: " << g[target] << " km\n";
}

int main() {
    int n = 5;
    vector<int> h = {10, 7, 6, 3, 0}; // Straight-line distance to Airport
    vector<vector<pair<int, int>>> adj(n);
    adj[0] = {{1, 4}, {2, 3}};         // Home -> Mall(4), Park(3)
    adj[1] = {{0, 4}, {3, 5}};         // Mall -> Home, Station(5)
    adj[2] = {{0, 3}, {3, 4}, {4, 8}}; // Park -> Home, Station(4), Airport(8)
    adj[3] = {{1, 5}, {2, 4}, {4, 3}}; // Station -> Mall, Park, Airport(3)
    adj[4] = {{2, 8}, {3, 3}};         // Airport -> Park, Station

    aStar(0, 4, adj, h); // Run A* from Home(0) to Airport(4)
    return 0; // End program
}
