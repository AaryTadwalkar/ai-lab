#include <iostream> // For console output
#include <vector>   // For 1D particles
#include <cmath>    // For cos()
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

// Solar energy (kW) peaks at optimal sun angle = 32 degrees
double solarPower(double angle) {
    double rad = (angle - 32.0) * 3.14159 / 180.0;
    return 1000.0 * cos(rad);
}

void runPSO(int P, int iterations) {
    vector<double> pos(P), vel(P, 0.0), pBest(P), pBestVal(P);
    double gBest = 0, gBestVal = -1;

    for (int i = 0; i < P; i++) {
        pos[i] = rand01() * 90.0;
        pBest[i] = pos[i];
        pBestVal[i] = solarPower(pos[i]);
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }
    double initAngle = pos[0];
    double initPower = solarPower(pos[0]);

    for (int it = 0; it < iterations; it++) {
        for (int i = 0; i < P; i++) {
            vel[i] = 0.5 * vel[i] + 1.5 * rand01() * (pBest[i] - pos[i]) + 1.5 * rand01() * (gBest - pos[i]);
            pos[i] = bound(pos[i] + vel[i], 0.0, 90.0);
            double v = solarPower(pos[i]);
            if (v > pBestVal[i]) { pBestVal[i] = v; pBest[i] = pos[i]; }
            if (v > gBestVal) { gBestVal = v; gBest = pos[i]; }
        }
    }
    cout << "Initial Angle: " << initAngle << " deg -> Power: " << initPower << " kW\n";
    cout << "Optimal Angle: " << gBest << " deg -> Max Power: " << gBestVal << " kW\n";
}

int main() {
    srand(time(0));
    runPSO(6, 30); // 6 particles, 30 iterations
    return 0; // End program
}
