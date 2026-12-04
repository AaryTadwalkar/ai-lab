#include <iostream> // For console output
#include <vector>   // For particles
#include <cmath>    // For fabs()
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

double lo[4] = {0.001, 16, 16, 1}; // Min bounds for {LR, neurons, batch, layers}
double hi[4] = {0.05, 128, 128, 6}; // Max bounds
double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double a, double b) {
    if (val < a) return a;
    if (val > b) return b;
    return val;
}

double valAcc(vector<double>& h) {
    double loss = fabs(h[0] - 0.005) * 400.0 + fabs(h[1] - 64.0) * 0.1
                + fabs(h[2] - 32.0) * 0.1 + fabs(h[3] - 3.0) * 2.0;
    return 98.0 - loss;
}

void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 4; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], lo[d], hi[d]);
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(4));
    vector<vector<double>> vel(P, vector<double>(4, 0.0));
    vector<vector<double>> pBest(P, vector<double>(4));
    vector<double> pBestVal(P), gBest(4);
    double gBestVal = -1e9;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 4; d++) pos[i][d] = lo[d] + rand01() * (hi[d] - lo[d]);
        pBest[i] = pos[i];
        pBestVal[i] = valAcc(pos[i]);
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }
    double before = valAcc(pos[0]);

    for (int it = 0; it < iterations; it++) {
        for (int i = 0; i < P; i++) {
            updateParticle(pos[i], vel[i], pBest[i], gBest);
            double v = valAcc(pos[i]);
            if (v > pBestVal[i]) { pBestVal[i] = v; pBest[i] = pos[i]; }
            if (v > gBestVal) { gBestVal = v; gBest = pos[i]; }
        }
    }
    cout << "Before PSO Acc: " << before << "% -> After PSO Acc: " << gBestVal << "%\n";
    cout << "Best Hyperparams -> LR: " << gBest[0] << ", Neurons: " << (int)gBest[1]
         << ", Batch: " << (int)gBest[2] << ", Layers: " << (int)gBest[3] << "\n";
}

int main() {
    srand(time(0));
    runPSO(8, 40); // 8 particles, 40 iterations
    return 0; // End program
}
