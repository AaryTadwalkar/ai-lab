#include <iostream> // For console output
#include <vector>   // For particles and velocities
#include <cmath>    // For fabs()
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

double idealG[4] = {45.0, 60.0, 30.0, 50.0}; // Ideal green durations

double rand01() { return (double)rand() / RAND_MAX; } // Random decimal in [0, 1]

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

// Fitness = average vehicle waiting time across 4 signals (minimize)
double calc_fitness(vector<double>& x) {
    double wait = 0;
    for (int i = 0; i < 4; i++) wait += fabs(x[i] - idealG[i]) * 1.5 + 10.0;
    return wait / 4.0;
}

// Update velocity and position for one particle
void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 4; d++) {
        double r1 = rand01();
        double r2 = rand01();
        vel[d] = 0.5 * vel[d] + 1.5 * r1 * (pBest[d] - pos[d]) + 1.5 * r2 * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], 15.0, 90.0); // Enforce [15, 90] sec limits
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(4));
    vector<vector<double>> vel(P, vector<double>(4, 0.0));
    vector<vector<double>> pBest(P, vector<double>(4));
    vector<double> pBestVal(P);
    vector<double> gBest(4);
    double gBestVal = 1e9;

    // Step 1: Initialize random particles
    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 4; d++) pos[i][d] = 15.0 + rand01() * 75.0;
        pBest[i] = pos[i];
        pBestVal[i] = calc_fitness(pos[i]);
        if (pBestVal[i] < gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }

    // Step 2: PSO update iterations
    for (int it = 1; it <= iterations; it++) {
        for (int i = 0; i < P; i++) {
            updateParticle(pos[i], vel[i], pBest[i], gBest);
            double val = calc_fitness(pos[i]);
            if (val < pBestVal[i]) { pBestVal[i] = val; pBest[i] = pos[i]; }
            if (val < gBestVal) { gBestVal = val; gBest = pos[i]; }
        }
        if (it % 5 == 0) {
            cout << "Iter " << it << " | Wait: " << gBestVal << "s | " << string((int)gBestVal / 2, '*') << "\n";
        }
    }

    cout << "\nOptimized Green Times: ";
    for (int d = 0; d < 4; d++) cout << "S" << d + 1 << "=" << (int)gBest[d] << "s ";
    cout << "| Min Wait: " << gBestVal << "s\n";
}

int main() {
    srand(time(0));
    runPSO(6, 25); // 6 particles, 25 iterations
    return 0; // End program
}
