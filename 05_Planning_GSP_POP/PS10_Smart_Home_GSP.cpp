#include <iostream> // For console output
#include <vector>   // For operators & plan
#include <stack>    // For Goal Stack
#include <set>      // For world state
using namespace std;

struct Action {
    string name;             // Action label
    vector<string> pre, add; // Preconditions and add-effects
};

// Iterative Goal Stack Planning engine
vector<string> runGSP(set<string>& state, vector<Action>& ops, vector<string>& goals) {
    stack<string> gs;
    for (int i = 0; i < goals.size(); i++) gs.push(goals[i]);

    vector<string> plan;
    while (!gs.empty()) {
        string top = gs.top();
        gs.pop();
        if (state.count(top)) continue; // Already satisfied

        bool isAction = false;
        for (int i = 0; i < ops.size(); i++) {
            if (ops[i].name == top) {
                for (int a = 0; a < ops[i].add.size(); a++) state.insert(ops[i].add[a]);
                plan.push_back(ops[i].name);
                isAction = true;
                break;
            }
        }
        if (isAction) continue;

        for (int i = 0; i < ops.size(); i++) {
            if (ops[i].add[0] == top) {
                gs.push(ops[i].name);
                for (int p = 0; p < ops[i].pre.size(); p++) {
                    if (!state.count(ops[i].pre[p])) gs.push(ops[i].pre[p]);
                }
                break;
            }
        }
    }
    return plan;
}

int main() {
    set<string> state = {"PowerON", "DoorLocked", "CurtainsClosed"}; // Initial home state
    vector<Action> ops = {
        {"TurnOnLights()",   {"PowerON"},        {"LightsON"}},
        {"TurnOnAC()",       {"PowerON"},        {"ACON"}},
        {"UnlockMainDoor()", {"DoorLocked"},     {"DoorUnlocked"}},
        {"OpenCurtains()",   {"CurtainsClosed"}, {"CurtainsOpen"}}
    };
    vector<string> goals = {"CurtainsOpen", "DoorUnlocked", "ACON", "LightsON"}; // Arrival goals

    vector<string> plan = runGSP(state, ops, goals); // Run GSP
    cout << "Smart Home Arrival Plan (GSP):\n";
    for (int i = 0; i < plan.size(); i++) cout << i + 1 << ". " << plan[i] << "\n";
    return 0; // End program
}
