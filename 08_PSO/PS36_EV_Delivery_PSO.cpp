#include <iostream> // For console output
#include <vector>   // For particles
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

int eReq[30] = {15,20,12,18,25,10,14,22,16,19, 11,24,13,17,21,15,18,20,12,16, 14,23,19,11,17,20,15,13,22,18};
double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

// Fitness = total EV energy + battery overflow penalty (>100 kWh)
double calc_fitness(vector<double>& x) {
    int evLoad[10] = {0};
    int total = 0;
    for (int i = 0; i < 30; i++) {
        int ev = (int)bound(x[i], 0.0, 9.0);
        int cost = eReq[i] + (ev % 3);
        evLoad[ev] += cost;
        total += cost;
    }
    for (int e = 0; e < 10; e++) {
        if (evLoad[e] > 100) total += (evLoad[e] - 100) * 50;
    }
    return total;
}

void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 30; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], 0.0, 9.0);
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(30));
    vector<vector<double>> vel(P, vector<double>(30, 0.0));
    vector<vector<double>> pBest(P, vector<double>(30));
    vector<double> pBestVal(P), gBest(30);
    double gBestVal = 1e9;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 30; d++) pos[i][d] = rand() % 10;
        pBest[i] = pos[i];
        pBestVal[i] = calc_fitness(pos[i]);
        if (pBestVal[i] < gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }
    double before = gBestVal;

    for (int it = 0; it < iterations; it++) {
        for (int i = 0; i < P; i++) {
            updateParticle(pos[i], vel[i], pBest[i], gBest);
            double v = calc_fitness(pos[i]);
            if (v < pBestVal[i]) { pBestVal[i] = v; pBest[i] = pos[i]; }
            if (v < gBestVal) { gBestVal = v; gBest = pos[i]; }
        }
    }
    cout << "EV Fleet Energy -> Before PSO: " << before << " kWh | After PSO: " << gBestVal << " kWh\n";
}

int main() {
    srand(time(0));
    runPSO(8, 40); // 8 particles, 40 iterations
    return 0; // End program
}
