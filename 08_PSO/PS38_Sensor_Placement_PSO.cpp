#include <iostream> // For console output
#include <vector>   // For particles
#include <cmath>    // For sqrt()
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

// Fitness = % of 10x10 area covered by 4 sensors (radius = 3.5)
double calc_coverage(vector<double>& s) {
    int cov = 0;
    for (int x = 0; x < 10; x++) {
        for (int y = 0; y < 10; y++) {
            for (int k = 0; k < 4; k++) {
                double dx = x - s[2 * k];
                double dy = y - s[2 * k + 1];
                if (sqrt(dx * dx + dy * dy) <= 3.5) { cov++; break; }
            }
        }
    }
    return cov;
}

void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 8; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], 0.0, 9.0);
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(8));
    vector<vector<double>> vel(P, vector<double>(8, 0.0));
    vector<vector<double>> pBest(P, vector<double>(8));
    vector<double> pBestVal(P), gBest(8);
    double gBestVal = -1;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 8; d++) pos[i][d] = rand01() * 9.0;
        pBest[i] = pos[i];
        pBestVal[i] = calc_coverage(pos[i]);
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }

    for (int it = 0; it < iterations; it++) {
        for (int i = 0; i < P; i++) {
            updateParticle(pos[i], vel[i], pBest[i], gBest);
            double v = calc_coverage(pos[i]);
            if (v > pBestVal[i]) { pBestVal[i] = v; pBest[i] = pos[i]; }
            if (v > gBestVal) { gBestVal = v; gBest = pos[i]; }
        }
    }
    cout << "Optimal Sensor Placement (Max Coverage: " << gBestVal << "%):\n";
    for (int k = 0; k < 4; k++) cout << "Sensor " << k + 1 << ": (" << gBest[2*k] << ", " << gBest[2*k+1] << ")\n";
}

int main() {
    srand(time(0));
    runPSO(8, 35); // 8 particles, 35 iterations
    return 0; // End program
}
