#include <iostream>  // For console output
#include <vector>    // For adjacency list and arrays
#include <queue>     // For BFS queue
#include <stack>     // For iterative DFS stack
#include <algorithm> // For reverse()
using namespace std;

vector<string> names; // Stores building names

// Reconstruct and print route from start to target using parent array
int printRoute(int target, vector<int>& parent) {
    vector<int> route; // Stores traced path
    for (int v = target; v != -1; v = parent[v]) {
        route.push_back(v); // Walk backwards to start
    }
    reverse(route.begin(), route.end()); // Reverse to start -> target

    cout << "\nRoute: ";
    for (int i = 0; i < route.size(); i++) {
        cout << names[route[i]] << " -> "; // Print building name
    }
    cout << "Done\n";
    int edges = route.size() - 1; // Number of edges in path
    cout << "Path length (edges): " << edges << "\n";
    return edges; // Return edge count for comparison
}

// Iterative BFS using queue (finds shortest path in edges)
int bfs(int start, int target, vector<vector<int>>& adj) {
    int n = adj.size();             // Total buildings
    vector<bool> visited(n, false); // Track visited buildings
    vector<int> parent(n, -1);      // Track parent of each building
    queue<int> q;                   // FIFO queue for BFS
    int count = 0;                  // Count visited nodes

    visited[start] = true; // Mark start visited
    q.push(start);         // Push start into queue

    cout << "\n--- BFS ---\nVisited: ";
    while (!q.empty()) {
        int curr = q.front(); // Get front building
        q.pop();              // Remove from queue
        count++;              // Increment explored counter
        cout << names[curr] << " -> ";

        if (curr == target) break; // Stop when SafeZone is reached

        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i]; // Connected building
            if (!visited[next]) {
                visited[next] = true; // Mark visited
                parent[next] = curr;  // Record parent
                q.push(next);         // Add to queue
            }
        }
    }
    if (!visited[target]) {
        cout << "\nPath does NOT exist!\n";
        return -1;
    }
    int edges = printRoute(target, parent); // Print path and edge count
    cout << "Nodes explored: " << count << "\n";
    return edges;
}

// Iterative DFS using stack (no recursion)
int dfs(int start, int target, vector<vector<int>>& adj) {
    int n = adj.size();             // Total buildings
    vector<bool> visited(n, false); // Track visited buildings
    vector<int> parent(n, -1);      // Track parent of each building
    stack<int> s;                   // LIFO stack for DFS
    int count = 0;                  // Count visited nodes

    visited[start] = true; // Mark start visited
    s.push(start);         // Push start onto stack

    cout << "\n--- DFS ---\nVisited: ";
    while (!s.empty()) {
        int curr = s.top(); // Get top building
        s.pop();            // Remove from stack
        count++;            // Increment explored counter
        cout << names[curr] << " -> ";

        if (curr == target) break; // Stop when SafeZone is reached

        for (int i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i]; // Connected building
            if (!visited[next]) {
                visited[next] = true; // Mark visited
                parent[next] = curr;  // Record parent
                s.push(next);         // Push onto stack
            }
        }
    }
    if (!visited[target]) {
        cout << "\nPath does NOT exist!\n";
        return -1;
    }
    int edges = printRoute(target, parent); // Print path and edge count
    cout << "Nodes explored: " << count << "\n";
    return edges;
}

int main() {
    names = {"CS_Block", "Library", "Lab", "Canteen", "Ground", "SafeZone"}; // Campus buildings
    vector<vector<int>> campus = {
        {1, 2},    // 0: CS_Block -> Library, Lab
        {0, 3, 4}, // 1: Library -> CS_Block, Canteen, Ground
        {0, 4},    // 2: Lab -> CS_Block, Ground
        {1, 5},    // 3: Canteen -> Library, SafeZone
        {1, 2, 5}, // 4: Ground -> Library, Lab, SafeZone
        {3, 4}     // 5: SafeZone -> Canteen, Ground
    };

    int bfsEdges = bfs(0, 5, campus); // Run BFS from CS_Block (0) to SafeZone (5)
    int dfsEdges = dfs(0, 5, campus); // Run DFS from CS_Block (0) to SafeZone (5)

    cout << "\n--- Comparison ---\n";
    cout << "BFS edges: " << bfsEdges << ", DFS edges: " << dfsEdges << "\n";
    cout << "BFS always guarantees the shortest path in number of edges.\n";
    return 0; // End program
}
