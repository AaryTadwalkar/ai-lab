#include <iostream>  // For console output
#include <vector>    // For adjacency list and arrays
#include <queue>     // For min-heap priority_queue
#include <algorithm> // For reverse()
#include <cmath>     // For sqrt()
using namespace std;

vector<string> names = {"S", "A", "B", "C", "G"}; // City intersections

// Print Open and Closed lists after each A* iteration
void printOpenClosed(int iter, int curr, vector<bool>& inOpen, vector<bool>& closed) {
    cout << "Iter " << iter << " (Expanded " << names[curr] << ") | Open: { ";
    for (int i = 0; i < names.size(); i++) {
        if (inOpen[i]) cout << names[i] << " ";
    }
    cout << "} | Closed: { ";
    for (int i = 0; i < names.size(); i++) {
        if (closed[i]) cout << names[i] << " ";
    }
    cout << "}\n";
}

// A* Search engine using min-heap priority queue
void aStar(int start, int target, vector<vector<pair<int, int>>>& adj, vector<int>& h) {
    int n = adj.size();
    vector<int> g(n, 1e9);         // Actual travel time from S
    vector<int> parent(n, -1);     // Parent pointers for route
    vector<bool> closed(n, false); // Expanded (closed) nodes
    vector<bool> inOpen(n, false); // Currently in open list

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    int iter = 0; // Iteration counter

    g[start] = 0;
    pq.push({h[start], start}); // Push {f, node}
    inOpen[start] = true;

    cout << "--- A* Ambulance Dispatch ---\n";
    while (!pq.empty()) {
        int curr = pq.top().second; // Node with minimum f = g + h
        pq.pop();

        if (closed[curr]) continue; // Skip stale entry
        inOpen[curr] = false;
        closed[curr] = true;
        iter++;

        if (curr != target) {
            for (int i = 0; i < adj[curr].size(); i++) {
                int next = adj[curr][i].first;  // Neighbor intersection
                int cost = adj[curr][i].second; // Road travel time

                if (!closed[next] && g[curr] + cost < g[next]) {
                    g[next] = g[curr] + cost; // Update g(next)
                    parent[next] = curr;      // Save parent
                    int f = g[next] + h[next];// f = g + h
                    pq.push({f, next});       // Push into Open list
                    inOpen[next] = true;
                }
            }
        }
        printOpenClosed(iter, curr, inOpen, closed); // Show lists
        if (curr == target) break;                   // Goal reached
    }

    vector<int> route; // Reconstruct shortest path
    for (int v = target; v != -1; v = parent[v]) route.push_back(v);
    reverse(route.begin(), route.end());

    cout << "\nOptimal Ambulance Route: ";
    for (int i = 0; i < route.size(); i++) cout << names[route[i]] << " -> ";
    cout << "ARRIVED\nTotal Travel Time: " << g[target] << " mins\n";
}

int main() {
    int n = 5; // 5 intersections: S(0), A(1), B(2), C(3), G(4)
    int X[5] = {0, 2, 1, 4, 6}; // 2D GPS X coordinates
    int Y[5] = {0, 2, 4, 3, 4}; // 2D GPS Y coordinates

    vector<int> h(n); // Euclidean heuristic to G(4)
    for (int i = 0; i < n; i++) {
        int dx = X[i] - X[4];
        int dy = Y[i] - Y[4];
        h[i] = (int)sqrt(dx * dx + dy * dy);
    }

    // Undirected weighted graph: {neighbor, travel_time_minutes}
    vector<vector<pair<int, int>>> adj(n);
    adj[0] = {{1, 3}, {2, 5}};         // S -> A(3), B(5)
    adj[1] = {{0, 3}, {2, 3}, {3, 4}}; // A -> S, B(3), C(4)
    adj[2] = {{0, 5}, {1, 3}, {4, 6}}; // B -> S, A, G(6)
    adj[3] = {{1, 4}, {4, 3}};         // C -> A, G(3)
    adj[4] = {{2, 6}, {3, 3}};         // G -> B, C

    aStar(0, 4, adj, h); // Run A* from S(0) to G(4)
    return 0; // End program
}
