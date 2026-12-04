#include <iostream> // For console output
#include <vector>   // For STRIPS operators & plan
#include <stack>    // For Goal Stack
#include <set>      // For world state facts
using namespace std;

struct Action {
    string name;             // Action label
    vector<string> pre;      // Required preconditions
    vector<string> add, del; // Added and deleted facts
};

// Goal Stack Planning engine (iterative using stack)
vector<string> runGSP(set<string>& state, vector<Action>& ops, vector<string>& goals) {
    stack<string> gs; // Goal stack
    for (int i = 0; i < goals.size(); i++) gs.push(goals[i]); // Push goals

    vector<string> plan; // Final action plan
    while (!gs.empty()) {
        string top = gs.top(); // Peek top item
        gs.pop();              // Pop from stack
        if (state.count(top)) continue; // Fact already true

        // Check if top is an action ready to execute
        bool isAction = false;
        for (int i = 0; i < ops.size(); i++) {
            if (ops[i].name == top) {
                for (int d = 0; d < ops[i].del.size(); d++) state.erase(ops[i].del[d]);
                for (int a = 0; a < ops[i].add.size(); a++) state.insert(ops[i].add[a]);
                plan.push_back(ops[i].name); // Record executed action
                isAction = true;
                break;
            }
        }
        if (isAction) continue;

        // Otherwise top is a subgoal: find operator that achieves it
        for (int i = 0; i < ops.size(); i++) {
            bool achieves = false;
            for (int a = 0; a < ops[i].add.size(); a++) {
                if (ops[i].add[a] == top) achieves = true;
            }
            if (achieves) {
                gs.push(ops[i].name); // Push action first
                for (int p = 0; p < ops[i].pre.size(); p++) {
                    if (!state.count(ops[i].pre[p])) gs.push(ops[i].pre[p]); // Push unsatisfied preconditions
                }
                break;
            }
        }
    }
    return plan;
}

int main() {
    set<string> state = {"At(Robot,Dock)", "At(Pkg,StorageA)", "HandEmpty"}; // Initial state
    vector<Action> ops = {
        {"Move(Dock,StorageA)",    {"At(Robot,Dock)"},                    {"At(Robot,StorageA)"}, {"At(Robot,Dock)"}},
        {"PickUp(Pkg,StorageA)",   {"At(Robot,StorageA)","At(Pkg,StorageA)","HandEmpty"}, {"Holding(Pkg)"}, {"At(Pkg,StorageA)","HandEmpty"}},
        {"Move(StorageA,Loading)", {"At(Robot,StorageA)"},                {"At(Robot,Loading)"},  {"At(Robot,StorageA)"}},
        {"LoadOnVehicle(Pkg)",     {"At(Robot,Loading)","Holding(Pkg)"},  {"OnVehicle(Pkg)","HandEmpty"}, {"Holding(Pkg)"}}
    };
    vector<string> goals = {"OnVehicle(Pkg)"}; // Goal state

    vector<string> plan = runGSP(state, ops, goals); // Run Goal Stack Planner
    cout << "Warehouse Robot Goal Stack Plan:\n";
    for (int i = 0; i < plan.size(); i++) cout << i + 1 << ". " << plan[i] << "\n";
    return 0; // End program
}
