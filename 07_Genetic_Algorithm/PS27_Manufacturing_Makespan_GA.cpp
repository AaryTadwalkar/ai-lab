#include <iostream>  // For console output
#include <vector>    // For product sequences
#include <algorithm> // For stable_sort, find, max, swap
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

// 5 products processed across 3 machines
int procTime[5][3] = {
    {4, 3, 5}, {2, 6, 3}, {5, 2, 4}, {3, 5, 2}, {6, 4, 3}
};

// Fitness = total makespan (completion time on Machine 3)
int calc_makespan(vector<int> seq) {
    int m[3] = {0, 0, 0};
    for (int i = 0; i < 5; i++) {
        int p = seq[i];
        m[0] = m[0] + procTime[p][0];
        m[1] = max(m[0], m[1]) + procTime[p][1];
        m[2] = max(m[1], m[2]) + procTime[p][2];
    }
    return m[2];
}

// Permutation crossover
vector<int> child_generate(vector<int> a, vector<int> b) {
    vector<int> child;
    child.push_back(a[0]);
    child.push_back(a[1]);
    for (int i = 0; i < 5; i++) {
        if (find(child.begin(), child.end(), b[i]) == child.end()) child.push_back(b[i]);
    }
    return child;
}

vector<int> mutate(vector<int> b) {
    int i = rand() % 5;
    int j = rand() % 5;
    swap(b[i], b[j]);
    return b;
}

bool cmpSpan(vector<int> a, vector<int> b) {
    return calc_makespan(a) < calc_makespan(b);
}

void runGA(vector<vector<int>>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpSpan);
        vector<int> p1 = pop[0];
        vector<int> p2 = pop[1];

        vector<int> c1 = child_generate(p1, p2);
        vector<int> c2 = child_generate(p2, p1);
        c2 = mutate(c2);

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpSpan);
        pop.resize(6);
        count++;
    }
}

int main() {
    srand(time(0));
    vector<int> base = {0, 1, 2, 3, 4};
    vector<vector<int>> pop;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 5; j++) swap(base[j], base[rand() % 5]);
        pop.push_back(base);
    }

    runGA(pop, 20); // Run Genetic Algorithm
    cout << "Optimal Production Schedule: ";
    for (int i = 0; i < 5; i++) cout << "P" << pop[0][i] + 1 << " -> ";
    cout << "DONE (Min Makespan: " << calc_makespan(pop[0]) << " hrs)\n";
    return 0; // End program
}
