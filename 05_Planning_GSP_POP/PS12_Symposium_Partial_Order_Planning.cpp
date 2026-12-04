#include <iostream> // For console output
#include <vector>   // For tasks and ordering constraints
#include <queue>    // For iterative topological linearization
using namespace std;

// Linearize a Partial Order Plan using Kahn's iterative queue algorithm
vector<int> runPOP(int n, vector<vector<int>>& adj) {
    vector<int> indeg(n, 0); // Count prerequisites for each task
    for (int u = 0; u < n; u++) {
        for (int i = 0; i < adj[u].size(); i++) {
            indeg[adj[u][i]]++;
        }
    }

    queue<int> q; // Ready tasks with 0 pending prerequisites
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) q.push(i);
    }

    vector<int> order; // Valid linearized execution plan
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            indeg[v]--;
            if (indeg[v] == 0) q.push(v); // Unlock dependent task
        }
    }
    return order;
}

int main() {
    vector<string> tasks = {
        "BookVenue",            // 0: No prerequisite
        "ConfirmSpeakers",      // 1: No prerequisite (parallel with BookVenue)
        "DistributeInvitations",// 2: Needs 0 and 1
        "InstallEquipment",     // 3: Needs 0
        "FinalEventPrep"        // 4: Needs 2 and 3
    };

    vector<vector<int>> adj = {
        {2, 3}, // 0 -> 2, 3
        {2},    // 1 -> 2
        {4},    // 2 -> 4
        {4},    // 3 -> 4
        {}      // 4 -> Done
    };

    cout << "Partial Order Constraints:\n";
    for (int u = 0; u < 5; u++)
        for (int i = 0; i < adj[u].size(); i++)
            cout << "  " << tasks[u] << " < " << tasks[adj[u][i]] << "\n";

    vector<int> plan = runPOP(5, adj); // Generate linearized execution plan
    cout << "\nValid Execution Plan (POP):\n";
    for (int i = 0; i < plan.size(); i++) {
        cout << i + 1 << ". " << tasks[plan[i]] << "\n";
    }
    return 0; // End program
}
