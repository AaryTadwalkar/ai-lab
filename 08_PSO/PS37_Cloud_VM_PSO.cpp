#include <iostream> // For console output
#include <vector>   // For particles
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

int tCPU[20] = {20,30,15,25,10,35,20,15,25,30, 18,22,12,28,16,24,14,26,20,15};
int tRAM[20] = {15,25,20,30,15,20,25,10,30,20, 20,15,18,22,25,15,20,18,15,25};
double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

// Fitness = peak VM load + overload penalty (>100 CPU or RAM)
double calc_fitness(vector<double>& x) {
    int cpu[10] = {0}, ram[10] = {0};
    for (int i = 0; i < 20; i++) {
        int vm = (int)bound(x[i], 0.0, 9.0);
        cpu[vm] += tCPU[i];
        ram[vm] += tRAM[i];
    }
    int maxL = 0, pen = 0;
    for (int v = 0; v < 10; v++) {
        if (cpu[v] > maxL) maxL = cpu[v];
        if (ram[v] > maxL) maxL = ram[v];
        if (cpu[v] > 100) pen += (cpu[v] - 100) * 50;
        if (ram[v] > 100) pen += (ram[v] - 100) * 50;
    }
    return maxL + pen;
}

void updateParticle(vector<double>& pos, vector<double>& vel, vector<double>& pBest, vector<double>& gBest) {
    for (int d = 0; d < 20; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        pos[d] = bound(pos[d] + vel[d], 0.0, 9.0);
    }
}

void runPSO(int P, int iterations) {
    vector<vector<double>> pos(P, vector<double>(20));
    vector<vector<double>> vel(P, vector<double>(20, 0.0));
    vector<vector<double>> pBest(P, vector<double>(20));
    vector<double> pBestVal(P), gBest(20);
    double gBestVal = 1e9;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 20; d++) pos[i][d] = rand() % 10;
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
    cout << "Cloud VM Imbalance -> Before: " << before << " | After PSO: " << gBestVal << "\n";
    for (int i = 0; i < 20; i++) cout << "Task " << i + 1 << " -> VM " << (int)bound(gBest[i], 0, 9) + 1 << "\n";
}

int main() {
    srand(time(0));
    runPSO(8, 40); // 8 particles, 40 iterations
    return 0; // End program
}
