#include <iostream> // For console output
#include <vector>   // For particles
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

int pTime[6] = {8, 6, 10, 7, 9, 5}; // Processing time per product
int mCost[3] = {10, 12, 8};         // Cost per hour on M1, M2, M3
double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

double calc_fitness(vector<double>& x) {
    int load[3] = {0, 0, 0}, cost = 0, pen = 0;
    for (int i = 0; i < 6; i++) {
        int m = (int)bound(x[i], 0.0, 2.0);
        load[m] += pTime[i];
        cost += pTime[i] * mCost[m];
    }
    int makespan = load[0];
    if (load[1] > makespan) makespan = load[1];
    if (load[2] > makespan) makespan = load[2];
    for (int m = 0; m < 3; m++) if (load[m] > 25) pen += (load[m] - 25) * 100;
    return cost + makespan * 5 + pen;
}

void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 6; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], 0.0, 2.0);
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(6));
    vector<vector<double>> vel(P, vector<double>(6, 0.0));
    vector<vector<double>> pBest(P, vector<double>(6));
    vector<double> pBestVal(P), gBest(6);
    double gBestVal = 1e9;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 6; d++) pos[i][d] = rand() % 3;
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
    cout << "Optimized Production Allocation (Score: " << gBestVal << "):\n";
    for (int i = 0; i < 6; i++) cout << "Product " << i + 1 << " -> Machine " << (int)bound(gBest[i], 0, 2) + 1 << "\n";
}

int main() {
    srand(time(0));
    runPSO(8, 30); // 8 particles, 30 iterations
    return 0; // End program
}
