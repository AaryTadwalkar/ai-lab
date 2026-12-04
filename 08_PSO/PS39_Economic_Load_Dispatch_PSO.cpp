#include <iostream> // For console output
#include <vector>   // For particles
#include <cmath>    // For fabs()
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

double minP[5] = {20, 30, 25, 20, 30};
double maxP[5] = {100, 120, 90, 80, 110};
double rate[5] = {12.0, 10.5, 14.0, 11.0, 13.5};
double DEMAND  = 300.0;
double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

double calc_fitness(vector<double>& p) {
    double cost = 0, sum = 0;
    for (int i = 0; i < 5; i++) { cost += p[i] * rate[i]; sum += p[i]; }
    return cost + fabs(sum - DEMAND) * 100.0; // Demand penalty
}

void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 5; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], minP[d], maxP[d]);
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(5));
    vector<vector<double>> vel(P, vector<double>(5, 0.0));
    vector<vector<double>> pBest(P, vector<double>(5));
    vector<double> pBestVal(P), gBest(5);
    double gBestVal = 1e9;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 5; d++) pos[i][d] = minP[d] + rand01() * (maxP[d] - minP[d]);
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
    double sumMW = 0;
    cout << "Optimal Power Dispatch (PSO):\n";
    for (int d = 0; d < 5; d++) { sumMW += gBest[d]; cout << "Gen " << d + 1 << ": " << gBest[d] << " MW\n"; }
    cout << "Total MW: " << sumMW << " | Cost Score: $" << gBestVal << "\n";
}

int main() {
    srand(time(0));
    runPSO(8, 60); // 8 particles, 60 iterations
    return 0; // End program
}
