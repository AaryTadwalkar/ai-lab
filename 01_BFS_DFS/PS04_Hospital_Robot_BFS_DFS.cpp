#include <iostream>  // For console output
#include <vector>    // For graph and arrays
#include <queue>     // For BFS queue
#include <stack>     // For iterative DFS stack
#include <algorithm> // For reverse()
using namespace std;

vector<string> names; // Hospital location names

// Trace route backwards from target to start and display it
void printRoute(int target, vector<int>& parent) {
    vector<int> route; // Stores final path
    for (int v = target; v != -1; v = parent[v]) {
        route.push_back(v); // Trace parent pointers
    }
    reverse(route.begin(), route.end()); // Reverse to Pharmacy -> PatientRoom

    cout << "\nRoute: ";
    for (int i = 0; i < route.size(); i++) {
        cout << names[route[i]] << " -> ";
    }
    cout << "Done\n";
    cout << "Path length (edges): " << route.size() - 1 << "\n";
}

// Iterative BFS using queue
int bfs(int start, int target, vector<vector<int>>& adj) {
    int n = adj.size();             // Total hospital locations
    vector<bool> visited(n, false); // Visited tracker
    vector<int> parent(n, -1);      // Parent tracker
    queue<int> q;                   // Queue for BFS
    int count = 0;                  // Explored node counter

    visited[start] = true; // Mark start visited
    q.push(start);         // Push start into queue

    cout << "\n--- BFS ---\nVisited: ";
    while (!q.empty()) {
        int curr = q.front(); // Get front location
        q.pop();              // Pop from queue
        count++;              // Increment explored count
        cout << names[curr] << " -> ";

        if (curr == target) break; // Stop at patient room

        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i];
            if (!visited[next]) {
                visited[next] = true; // Mark visited
                parent[next] = curr;  // Save parent
                q.push(next);         // Enqueue neighbor
            }
        }
    }
    if (!visited[target]) {
        cout << "\nPath does NOT exist!\n";
        return count;
    }
    printRoute(target, parent); // Print final route
    cout << "Nodes explored: " << count << "\n";
    return count;
}

// Iterative DFS using stack (no recursion)
int dfs(int start, int target, vector<vector<int>>& adj) {
    int n = adj.size();             // Total hospital locations
    vector<bool> visited(n, false); // Visited tracker
    vector<int> parent(n, -1);      // Parent tracker
    stack<int> s;                   // Stack for DFS
    int count = 0;                  // Explored node counter

    visited[start] = true; // Mark start visited
    s.push(start);         // Push start onto stack

    cout << "\n--- DFS ---\nVisited: ";
    while (!s.empty()) {
        int curr = s.top(); // Get top location
        s.pop();            // Pop from stack
        count++;            // Increment explored count
        cout << names[curr] << " -> ";

        if (curr == target) break; // Stop at patient room

        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i];
            if (!visited[next]) {
                visited[next] = true; // Mark visited
                parent[next] = curr;  // Save parent
                s.push(next);         // Push neighbor onto stack
            }
        }
    }
    if (!visited[target]) {
        cout << "\nPath does NOT exist!\n";
        return count;
    }
    printRoute(target, parent); // Print final route
    cout << "Nodes explored: " << count << "\n";
    return count;
}

int main() {
    names = {"Pharmacy", "Corridor", "Reception", "Lift", "Ward", "PatientRoom"};
    vector<vector<int>> hospital = {
        {1, 2},    // 0: Pharmacy -> Corridor, Reception
        {0, 3, 4}, // 1: Corridor -> Pharmacy, Lift, Ward
        {0, 3},    // 2: Reception -> Pharmacy, Lift
        {1, 2, 5}, // 3: Lift -> Corridor, Reception, PatientRoom
        {1, 5},    // 4: Ward -> Corridor, PatientRoom
        {3, 4}     // 5: PatientRoom -> Lift, Ward
    };

    int bfsCount = bfs(0, 5, hospital); // Pharmacy (0) -> PatientRoom (5)
    int dfsCount = dfs(0, 5, hospital); // Pharmacy (0) -> PatientRoom (5)

    cout << "\n--- Comparison ---\n";
    cout << "BFS explored " << bfsCount << " nodes, DFS explored " << dfsCount << " nodes.\n";
    return 0; // End program
}
