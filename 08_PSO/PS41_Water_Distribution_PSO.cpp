#include <iostream> // For console output
#include <vector>   // For particles
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

double minDem[5] = {40, 55, 30, 60, 45};
double maxCap[5] = {80, 90, 70, 100, 85};
double pumpE[5]  = {2.1, 1.8, 2.5, 1.9, 2.2};
double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

double calc_fitness(vector<double>& f) {
    double energy = 0, pen = 0;
    for (int i = 0; i < 5; i++) {
        energy += f[i] * pumpE[i];
        if (f[i] < minDem[i]) pen += (minDem[i] - f[i]) * 100.0;
    }
    return energy + pen;
}

void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 5; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], 0.0, maxCap[d]);
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(5));
    vector<vector<double>> vel(P, vector<double>(5, 0.0));
    vector<vector<double>> pBest(P, vector<double>(5));
    vector<double> pBestVal(P), gBest(5);
    double gBestVal = 1e9;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 5; d++) pos[i][d] = 20.0 + rand01() * (maxCap[d] - 20.0);
        pBest[i] = pos[i];
        pBestVal[i] = calc_fitness(pos[i]);
        if (pBestVal[i] < gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }

    for (int it = 0; it < iterations; it++) {
        for (int i = 0; i < P; i++) {
            updateParticle(pos[i], vel[i], pBest[i], gBest);
            double v = calc_fitness(pos[i]);
            if (v < pBestVal[i]) { pBestVal[i] = v; pBest[i] = pos[i]; }
            if (v < gBestVal) { gBestVal = v; gBest = pos[i]; }
        }
    }
    cout << "Energy-Efficient Water Distribution (Total Energy: " << gBestVal << "):\n";
    for (int d = 0; d < 5; d++) cout << "Area " << d + 1 << ": " << gBest[d] << " units (Min: " << minDem[d] << ")\n";
}

int main() {
    srand(time(0));
    runPSO(8, 50); // 8 particles, 50 iterations
    return 0; // End program
}
