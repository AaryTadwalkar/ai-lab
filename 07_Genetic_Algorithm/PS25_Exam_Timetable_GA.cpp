#include <iostream>  // For console output
#include <vector>    // For timetables
#include <algorithm> // For stable_sort
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

// Conflicting subject pairs across 10 subjects (15 slots: 5 days x 3 slots)
int confA[10] = {0, 0, 1, 2, 3, 4, 5, 6, 7, 8};
int confB[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0};

// Fitness = total conflicts (minimize to 0)
int calc_conflicts(vector<int> tt) {
    int pen = 0;
    for (int i = 0; i < 10; i++) {
        if (tt[confA[i]] == tt[confB[i]]) pen++; // Clash found
    }
    return pen;
}

// Single-point crossover: first 5 subjects from a, last 5 from b
vector<int> child_generate(vector<int> a, vector<int> b) {
    vector<int> child = a;
    for (int i = 5; i < 10; i++) child[i] = b[i];
    return child;
}

// Mutation: move one random subject to a random slot (0..14)
vector<int> mutate(vector<int> b) {
    int idx = rand() % 10;
    b[idx] = rand() % 15;
    return b;
}

bool cmpLower(vector<int> a, vector<int> b) {
    return calc_conflicts(a) < calc_conflicts(b); // Minimize conflicts
}

void runGA(vector<vector<int>>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpLower);
        vector<int> p1 = pop[0];
        vector<int> p2 = pop[1];

        vector<int> c1 = child_generate(p1, p2);
        vector<int> c2 = child_generate(p2, p1);
        c2 = mutate(c2);

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpLower);
        pop.resize(6);
        count++;
    }
}

int main() {
    srand(time(0));
    vector<vector<int>> pop(6, vector<int>(10));
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 10; j++) pop[i][j] = rand() % 15;

    runGA(pop, 30); // Run Genetic Algorithm
    cout << "Optimized Exam Timetable (Conflicts: " << calc_conflicts(pop[0]) << "):\n";
    for (int i = 0; i < 10; i++) {
        cout << "Subject " << i + 1 << " -> Day " << (pop[0][i] / 3) + 1
             << ", Slot " << (pop[0][i] % 3) + 1 << "\n";
    }
    return 0; // End program
}
