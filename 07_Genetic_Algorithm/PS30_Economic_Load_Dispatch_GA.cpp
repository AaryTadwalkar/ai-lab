#include <iostream>  // For console output
#include <vector>    // For generator outputs
#include <algorithm> // For stable_sort
#include <cmath>     // For fabs()
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

double minP[5] = {20, 30, 25, 20, 30};           // Min capacity (MW)
double maxP[5] = {100, 120, 90, 80, 110};        // Max capacity (MW)
double rate[5] = {12.0, 10.5, 14.0, 11.0, 13.5}; // Cost per MW
double DEMAND  = 300.0;                          // Required total MW

// Fitness = generation cost + heavy penalty if total MW != DEMAND
double calc_cost(vector<double> p) {
    double cost = 0, totalMW = 0;
    for (int i = 0; i < 5; i++) {
        cost += p[i] * rate[i];
        totalMW += p[i];
    }
    return cost + fabs(totalMW - DEMAND) * 100.0;
}

vector<double> child_generate(vector<double> a, vector<double> b) {
    vector<double> c = {a[0], a[1], a[2], b[3], b[4]};
    return c;
}

vector<double> mutate(vector<double> b) {
    int i = rand() % 5;
    b[i] = b[i] + (rand() % 21 - 10);
    if (b[i] < minP[i]) b[i] = minP[i]; // Capacity lower bound
    if (b[i] > maxP[i]) b[i] = maxP[i]; // Capacity upper bound
    return b;
}

bool cmpCost(vector<double> a, vector<double> b) {
    return calc_cost(a) < calc_cost(b);
}

void runGA(vector<vector<double>>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpCost);
        vector<double> p1 = pop[0];
        vector<double> p2 = pop[1];

        vector<double> c1 = child_generate(p1, p2);
        vector<double> c2 = child_generate(p2, p1);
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
    vector<vector<double>> pop = {
        {60,60,60,60,60}, {80,100,40,40,40}, {50,80,50,60,60}, {40,90,60,50,60}
    };

    runGA(pop, 60); // Run Genetic Algorithm
    double sumMW = 0;
    cout << "Optimal Generator Schedule (Demand = 300 MW):\n";
    for (int i = 0; i < 5; i++) {
        sumMW += pop[0][i];
        cout << "Generator " << i + 1 << ": " << pop[0][i] << " MW\n";
    }
    cout << "Total MW: " << sumMW << " | Cost Score: $" << calc_cost(pop[0]) << "\n";
    return 0; // End program
}
