#include <iostream>  // For console output
#include <vector>    // For population
#include <algorithm> // For stable_sort
#include <cmath>     // For fabs()
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

// Chromosome: {learningRate, hiddenLayers, neurons, batchSize}
double calc_val_acc(vector<double> hp) {
    double loss = fabs(hp[0] - 0.005) * 500.0 + fabs(hp[1] - 3.0) * 2.0
                + fabs(hp[2] - 64.0) * 0.1 + fabs(hp[3] - 32.0) * 0.1;
    return 98.0 - loss; // Validation accuracy (%)
}

vector<double> child_generate(vector<double> a, vector<double> b) {
    vector<double> c = {a[0], a[1], b[2], b[3]};
    return c;
}

vector<double> mutate(vector<double> b) {
    b[0] = b[0] + ((rand() % 5 - 2) * 0.001);
    if (b[0] < 0.001) b[0] = 0.001;
    if (b[0] > 0.05)  b[0] = 0.05;

    b[2] = b[2] + (rand() % 17 - 8);
    if (b[2] < 16.0)  b[2] = 16.0;
    if (b[2] > 128.0) b[2] = 128.0;
    return b;
}

bool cmpAcc(vector<double> a, vector<double> b) {
    return calc_val_acc(a) > calc_val_acc(b);
}

void runGA(vector<vector<double>>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpAcc);
        vector<double> p1 = pop[0];
        vector<double> p2 = pop[1];

        vector<double> c1 = child_generate(p1, p2);
        vector<double> c2 = child_generate(p2, p1);
        c2 = mutate(c2);

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpAcc);
        pop.resize(4);
        count++;
    }
}

int main() {
    srand(time(0));
    vector<vector<double>> pop = {
        {0.01, 2, 32, 64}, {0.002, 4, 96, 16}, {0.02, 1, 128, 32}, {0.008, 3, 48, 64}
    };

    runGA(pop, 30); // Run Genetic Algorithm
    cout << "Optimized Hyperparameters -> LR: " << pop[0][0] << ", Layers: " << pop[0][1]
         << ", Neurons: " << pop[0][2] << ", Batch: " << pop[0][3]
         << " | Val Acc: " << calc_val_acc(pop[0]) << "%\n";
    return 0; // End program
}
