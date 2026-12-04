#include <iostream>  // For console output
#include <vector>    // For EV assignments
#include <algorithm> // For stable_sort
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

// 30 customers assigned to 10 EVs (each EV battery capacity = 100 kWh)
int energyReq[30] = {15,20,12,18,25,10,14,22,16,19, 11,24,13,17,21,15,18,20,12,16, 14,23,19,11,17,20,15,13,22,18};
int BATTERY_CAP = 100;

// Fitness = total energy + penalty for any EV exceeding battery capacity
int calc_cost(vector<int> ch) {
    int evEnergy[10] = {0};
    int total = 0;
    for (int i = 0; i < 30; i++) {
        int ev = ch[i];
        int cost = energyReq[i] + (ev % 3); // Energy + slight route factor
        evEnergy[ev] += cost;
        total += cost;
    }
    for (int e = 0; e < 10; e++) {
        if (evEnergy[e] > BATTERY_CAP) total += (evEnergy[e] - BATTERY_CAP) * 50; // Penalty
    }
    return total;
}

vector<int> child_generate(vector<int> a, vector<int> b) {
    vector<int> c = a;
    for (int i = 15; i < 30; i++) c[i] = b[i]; // Second half from b
    return c;
}

vector<int> mutate(vector<int> b) {
    int idx = rand() % 30;
    b[idx] = rand() % 10; // Reassign one customer to another EV
    return b;
}

bool cmpCost(vector<int> a, vector<int> b) {
    return calc_cost(a) < calc_cost(b);
}

void runGA(vector<vector<int>>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpCost);
        vector<int> p1 = pop[0];
        vector<int> p2 = pop[1];

        vector<int> c1 = child_generate(p1, p2);
        vector<int> c2 = child_generate(p2, p1);
        c2 = mutate(c2);

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpCost);
        pop.resize(6);
        count++;
    }
}

int main() {
    srand(time(0));
    vector<vector<int>> pop(6, vector<int>(30));
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 30; j++) pop[i][j] = rand() % 10;

    runGA(pop, 40); // Run Genetic Algorithm
    cout << "Optimized EV Delivery Energy Cost: " << calc_cost(pop[0]) << " kWh\n";
    for (int e = 0; e < 10; e++) {
        cout << "EV " << e + 1 << ": ";
        for (int i = 0; i < 30; i++) if (pop[0][i] == e) cout << "C" << i + 1 << " ";
        cout << "\n";
    }
    return 0; // End program
}
