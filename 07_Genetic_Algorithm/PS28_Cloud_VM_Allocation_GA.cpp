#include <iostream>  // For console output
#include <vector>    // For VM allocations
#include <algorithm> // For stable_sort, max
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

int taskCPU[20] = {20,30,15,25,10,35,20,15,25,30, 18,22,12,28,16,24,14,26,20,15};
int taskRAM[20] = {15,25,20,30,15,20,25,10,30,20, 20,15,18,22,25,15,20,18,15,25};

// Fitness = peak VM load + heavy penalty for overloaded VMs (>100)
int calc_cost(vector<int> alloc) {
    int cpu[10] = {0}, ram[10] = {0};
    for (int i = 0; i < 20; i++) {
        int vm = alloc[i];
        cpu[vm] += taskCPU[i];
        ram[vm] += taskRAM[i];
    }
    int maxLoad = 0, penalty = 0;
    for (int v = 0; v < 10; v++) {
        if (cpu[v] > maxLoad) maxLoad = cpu[v];
        if (ram[v] > maxLoad) maxLoad = ram[v];
        if (cpu[v] > 100) penalty += (cpu[v] - 100) * 50;
        if (ram[v] > 100) penalty += (ram[v] - 100) * 50;
    }
    return maxLoad + penalty;
}

vector<int> child_generate(vector<int> a, vector<int> b) {
    vector<int> c = a;
    for (int i = 10; i < 20; i++) c[i] = b[i];
    return c;
}

vector<int> mutate(vector<int> b) {
    int idx = rand() % 20;
    b[idx] = rand() % 10;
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
    vector<vector<int>> pop(6, vector<int>(20));
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 20; j++) pop[i][j] = rand() % 10;

    int beforeCost = calc_cost(pop[0]); // Save initial score
    runGA(pop, 40);                     // Run Genetic Algorithm
    cout << "Load Score -> Before GA: " << beforeCost << " | After GA: " << calc_cost(pop[0]) << "\n";
    for (int i = 0; i < 20; i++) cout << "Task " << i + 1 << " -> VM " << pop[0][i] + 1 << "\n";
    return 0; // End program
}
