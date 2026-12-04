#include <iostream>  // For console output
#include <vector>    // For productivity matrix & chromosomes
#include <algorithm> // For stable_sort, find, swap
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

// Compatibility score of assigning employee i (0..7) to task j (0..7)
int prod[8][8] = {
    {9,2,7,8,6,4,5,3}, {6,4,3,7,8,9,2,5}, {5,8,9,4,3,6,7,2}, {7,6,5,9,4,8,3,6},
    {4,9,6,3,7,5,8,7}, {8,5,4,6,9,7,3,8}, {3,7,8,5,6,4,9,6}, {6,8,5,7,4,6,8,9}
};

// Fitness = sum of productivity scores (maximize)
int calc_fitness(vector<int> ch) {
    int total = 0;
    for (int i = 0; i < 8; i++) total += prod[i][ch[i]];
    return total;
}

// Permutation crossover: first 4 tasks from a + missing tasks from b
vector<int> child_generate(vector<int> a, vector<int> b) {
    vector<int> child;
    for (int i = 0; i < 4; i++) child.push_back(a[i]);
    for (int i = 0; i < 8; i++) {
        if (find(child.begin(), child.end(), b[i]) == child.end()) {
            child.push_back(b[i]);
        }
    }
    return child;
}

// Swap mutation: swap tasks of 2 random employees
vector<int> mutate(vector<int> b) {
    int i = rand() % 8;
    int j = rand() % 8;
    swap(b[i], b[j]);
    return b;
}

bool cmpHigher(vector<int> a, vector<int> b) {
    return calc_fitness(a) > calc_fitness(b); // Maximize productivity
}

void runGA(vector<vector<int>>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpHigher);
        vector<int> p1 = pop[0];
        vector<int> p2 = pop[1];

        vector<int> c1 = child_generate(p1, p2);
        vector<int> c2 = child_generate(p2, p1);
        c2 = mutate(c2);

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpHigher);
        pop.resize(6);
        count++;
    }
}

int main() {
    srand(time(0));
    vector<int> base = {0, 1, 2, 3, 4, 5, 6, 7};
    vector<vector<int>> pop;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 8; j++) swap(base[j], base[rand() % 8]);
        pop.push_back(base);
    }

    runGA(pop, 25); // Run Genetic Algorithm
    cout << "Optimal Employee-Task Allocation (Max Productivity: " << calc_fitness(pop[0]) << "):\n";
    for (int i = 0; i < 8; i++) {
        cout << "Employee " << i + 1 << " -> Task " << pop[0][i] + 1
             << " (Score: " << prod[i][pop[0][i]] << ")\n";
    }
    return 0; // End program
}
