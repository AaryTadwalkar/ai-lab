#include <iostream>  // For console output
#include <vector>    // For router cost matrix & path chromosomes
#include <algorithm> // For stable_sort
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

int costM[10][10]; // Transmission costs between 10 routers (0=Src .. 9=Dest)

// Fitness = total link cost along path 0 -> r1 -> r2 -> 9
int calc_cost(vector<int> path) {
    int total = 0;
    for (int i = 0; i + 1 < path.size(); i++) {
        total += costM[path[i]][path[i + 1]];
    }
    if (path[1] == path[2]) total += 999; // Penalize repeated router
    return total;
}

vector<int> child_generate(vector<int> a, vector<int> b) {
    vector<int> c = {0, a[1], b[2], 9}; // Take hop 1 from a, hop 2 from b
    return c;
}

vector<int> mutate(vector<int> b) {
    int pos = 1 + rand() % 2; // Mutate hop 1 or hop 2
    b[pos] = 1 + rand() % 8;  // Pick random intermediate router (1..8)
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
        pop.resize(4);
        count++;
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            costM[i][j] = (i == j) ? 0 : 10 + ((i * 7 + j * 3) % 25);

    vector<vector<int>> pop = {{0,1,5,9}, {0,2,6,9}, {0,3,7,9}, {0,4,8,9}};
    runGA(pop, 30); // Run Genetic Algorithm

    cout << "Optimized Network Route: ";
    for (int i = 0; i < pop[0].size(); i++) cout << "R" << pop[0][i] << " -> ";
    cout << "END (Min Cost: " << calc_cost(pop[0]) << ")\n";
    return 0; // End program
}
