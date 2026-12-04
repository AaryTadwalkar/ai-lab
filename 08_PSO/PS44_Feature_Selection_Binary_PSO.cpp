#include <iostream> // For console output
#include <vector>   // For binary particles
#include <cmath>    // For exp() sigmoid
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

double weights[20] = {6,0,5.5,-1,4.5,0,7,-0.5,0,5, -1,6.5,0,0,4,-0.5,5,0,-1,3.5};
double rand01() { return (double)rand() / RAND_MAX; }

double calcAcc(vector<int>& b) {
    double acc = 50.0;
    for (int i = 0; i < 20; i++) if (b[i] == 1) acc += weights[i];
    return acc;
}

double calc_fitness(vector<int>& b) {
    int ones = 0;
    for (int i = 0; i < 20; i++) ones += b[i];
    return calcAcc(b) - 0.5 * ones;
}

// Binary PSO update using sigmoid transfer function
void updateBinaryParticle(vector<int>& pos, vector<double>& vel, vector<int>& pBest, vector<int>& gBest) {
    for (int d = 0; d < 20; d++) {
        vel[d] = 0.5 * vel[d] + 1.5 * rand01() * (pBest[d] - pos[d]) + 1.5 * rand01() * (gBest[d] - pos[d]);
        double sig = 1.0 / (1.0 + exp(-vel[d])); // Probability of bit = 1
        if (rand01() < sig) pos[d] = 1;
        else pos[d] = 0;
    }
}

void runBinaryPSO(int P, int iterations) {
    vector<vector<int>> pos(P, vector<int>(20)), pBest(P, vector<int>(20));
    vector<vector<double>> vel(P, vector<double>(20, 0.0));
    vector<double> pBestVal(P);
    vector<int> gBest(20);
    double gBestVal = -1e9;

    for (int i = 0; i < P; i++) {
        for (int d = 0; d < 20; d++) pos[i][d] = rand() % 2;
        pBest[i] = pos[i];
        pBestVal[i] = calc_fitness(pos[i]);
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }

    for (int it = 0; it < iterations; it++) {
        for (int i = 0; i < P; i++) {
            updateBinaryParticle(pos[i], vel[i], pBest[i], gBest);
            double v = calc_fitness(pos[i]);
            if (v > pBestVal[i]) { pBestVal[i] = v; pBest[i] = pos[i]; }
            if (v > gBestVal) { gBestVal = v; gBest = pos[i]; }
        }
    }

    vector<int> all20(20, 1);
    cout << "All 20 Features Acc: " << calcAcc(all20) << "% | Fitness: " << calc_fitness(all20) << "\n";
    cout << "Binary PSO Subset:   ";
    for (int i = 0; i < 20; i++) cout << gBest[i];
    cout << "\nSelected Acc: " << calcAcc(gBest) << "% | Fitness: " << gBestVal << "\n";
}

int main() {
    srand(time(0));
    runBinaryPSO(8, 35); // 8 particles, 35 iterations
    return 0; // End program
}
