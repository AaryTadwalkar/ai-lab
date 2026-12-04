#include <iostream>  // For console output
#include <vector>    // For graph and arrays
#include <queue>     // For BFS queue
#include <stack>     // For iterative DFS stack
#include <algorithm> // For reverse()
using namespace std;

vector<string> names; // Junction names

// Print path from reservoir to target junction
void printRoute(int target, vector<int>& parent) {
    vector<int> route;
    for (int v = target; v != -1; v = parent[v]) route.push_back(v);
    reverse(route.begin(), route.end());

    cout << "\nRoute: ";
    for (int i = 0; i < route.size(); i++) cout << names[route[i]] << " -> ";
    cout << "Reached\n";
}

// Print all junctions that were never visited
void printUnreachable(vector<bool>& visited) {
    cout << "Unreachable junctions: ";
    bool any = false;
    for (int i = 0; i < visited.size(); i++) {
        if (!visited[i]) {
            cout << names[i] << " "; // Print disconnected junction
            any = true;
        }
    }
    if (!any) cout << "None";
    cout << "\n";
}

// Iterative BFS to check full water network connectivity
void bfs(int start, int target, vector<vector<int>>& adj) {
    int n = adj.size();
    vector<bool> visited(n, false); // Visited junctions
    vector<int> parent(n, -1);      // Parent pointers
    queue<int> q;                   // BFS queue

    visited[start] = true; // Start at Reservoir
    q.push(start);

    cout << "\n--- BFS ---\nVisited: ";
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        cout << names[curr] << " -> ";

        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i];
            if (!visited[next]) {
                visited[next] = true; // Mark reachable
                parent[next] = curr;  // Store parent
                q.push(next);         // Enqueue neighbor
            }
        }
    }
    if (visited[target]) printRoute(target, parent);
    else cout << "\nPath does NOT exist!\n";
    printUnreachable(visited); // Show isolated junctions
}

// Iterative DFS using stack (no recursion)
void dfs(int start, int target, vector<vector<int>>& adj) {
    int n = adj.size();
    vector<bool> visited(n, false); // Visited junctions
    vector<int> parent(n, -1);      // Parent pointers
    stack<int> s;                   // DFS stack

    visited[start] = true; // Start at Reservoir
    s.push(start);

    cout << "\n--- DFS ---\nVisited: ";
    while (!s.empty()) {
        int curr = s.top();
        s.pop();
        cout << names[curr] << " -> ";

        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i];
            if (!visited[next]) {
                visited[next] = true; // Mark reachable
                parent[next] = curr;  // Store parent
                s.push(next);         // Push onto stack
            }
        }
    }
    if (visited[target]) printRoute(target, parent);
    else cout << "\nPath does NOT exist!\n";
    printUnreachable(visited); // Show isolated junctions
}

int main() {
    names = {"Reservoir", "J1", "J2", "Residential", "J4", "Isolated_J5"};
    vector<vector<int>> pipes = {
        {1, 2},    // 0: Reservoir -> J1, J2
        {0, 3},    // 1: J1 -> Reservoir, Residential
        {0, 4},    // 2: J2 -> Reservoir, J4
        {1, 4},    // 3: Residential -> J1, J4
        {2, 3},    // 4: J4 -> J2, Residential
        {}         // 5: Isolated_J5 (unreachable)
    };

    bfs(0, 3, pipes); // Check connectivity Reservoir (0) -> Residential (3) via BFS
    dfs(0, 3, pipes); // Check connectivity Reservoir (0) -> Residential (3) via DFS
    return 0; // End program
}
