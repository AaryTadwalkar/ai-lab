#include <iostream>  // For console output
#include <vector>    // For signal timing chromosomes
#include <algorithm> // For stable_sort
#include <cmath>     // For fabs()
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

double idealGreen[4] = {45.0, 60.0, 30.0, 50.0}; // Ideal green durations

// Fitness = average vehicle waiting time across 4 signals (minimize)
double calc_wait(vector<double> g) {
    double wait = 0;
    for (int i = 0; i < 4; i++) wait += fabs(g[i] - idealGreen[i]) * 1.5 + 10.0;
    return wait / 4.0;
}

vector<double> child_generate(vector<double> a, vector<double> b) {
    vector<double> c = {a[0], a[1], b[2], b[3]}; // Combine 2 signals from each parent
    return c;
}

vector<double> mutate(vector<double> b) {
    int idx = rand() % 4;
    b[idx] = b[idx] + (rand() % 11 - 5); // Small step mutation
    if (b[idx] < 15.0) b[idx] = 15.0;    // Min bound
    if (b[idx] > 90.0) b[idx] = 90.0;    // Max bound
    return b;
}

bool cmpWait(vector<double> a, vector<double> b) {
    return calc_wait(a) < calc_wait(b);
}

void runGA(vector<vector<double>>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpWait);
        vector<double> p1 = pop[0];
        vector<double> p2 = pop[1];

        vector<double> c1 = child_generate(p1, p2);
        vector<double> c2 = child_generate(p2, p1);
        c2 = mutate(c2);

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpWait);
        pop.resize(4);
        count++;
    }
}

int main() {
    srand(time(0));
    vector<vector<double>> pop = {
        {20, 20, 20, 20}, {80, 80, 80, 80}, {30, 70, 50, 25}, {60, 40, 20, 75}
    };

    cout << "Initial Avg Wait Time: " << calc_wait(pop[0]) << " sec\n";
    runGA(pop, 40); // Run Genetic Algorithm
    cout << "Optimized Avg Wait Time: " << calc_wait(pop[0]) << " sec\nGreen Times: ";
    for (int i = 0; i < 4; i++) cout << "S" << i + 1 << "=" << pop[0][i] << "s ";
    cout << "\n";
    return 0; // End program
}
