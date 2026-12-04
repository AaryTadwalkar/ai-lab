#include <iostream> // For console output
#include <vector>   // For particles
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

int linkCost[10][10]; // Transmission cost + delay between 10 routers
double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

// Path cost: R0 -> hop1 -> hop2 -> R9
double calc_fitness(vector<double>& x) {
    int h1 = (int)bound(x[0], 1.0, 8.0);
    int h2 = (int)bound(x[1], 1.0, 8.0);
    if (h1 == h2) return 9999.0; // Avoid duplicate hop
    return linkCost[0][h1] + linkCost[h1][h2] + linkCost[h2][9];
}

void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 2; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], 1.0, 8.0);
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(2)), vel(P, vector<double>(2, 0.0)), pBest(P, vector<double>(2));
    vector<double> pBestVal(P), gBest(2);
    double gBestVal = 1e9;

    for (int i = 0; i < P; i++) {
        pos[i][0] = 1 + rand() % 8;
        pos[i][1] = 1 + rand() % 8;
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
    cout << "Optimized PSO Route: R0 -> R" << (int)gBest[0] << " -> R" << (int)gBest[1]
         << " -> R9 (Min Cost+Delay: " << gBestVal << ")\n";
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            linkCost[i][j] = (i == j) ? 0 : 5 + ((i * 7 + j * 5) % 20);

    runPSO(8, 30); // 8 particles, 30 iterations
    return 0; // End program
}
