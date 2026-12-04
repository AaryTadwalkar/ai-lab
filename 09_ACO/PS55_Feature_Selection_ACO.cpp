#include <iostream> // For console output
#include <vector>   // For feature subset
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
double weights[20] = {6,0,5.5,-1,4.5,0,7,-0.5,0,5, -1,6.5,0,0,4,-0.5,5,0,-1,3.5};
double phero[20][2]; // [feature][0=exclude, 1=include]

double calcAcc(vector<int>& s) {
    double acc = 50.0;
    for (int i = 0; i < 20; i++) if (s[i] == 1) acc += weights[i];
    return acc;
}

double calc_fitness(vector<int>& s) {
    int ones = 0;
    for (int i = 0; i < 20; i++) ones += s[i];
    return calcAcc(s) - 0.5 * ones;
}

vector<int> antSubset() {
    vector<int> sub(20, 0);
    for (int f = 0; f < 20; f++) {
        vector<double> scores = {phero[f][0], phero[f][1]};
        discrete_distribution<> lottery(scores.begin(), scores.end());
        sub[f] = lottery(gen);
    }
    return sub;
}

void evaporate() {
    for (int f = 0; f < 20; f++) { phero[f][0] *= 0.5; phero[f][1] *= 0.5; }
}

void deposit(vector<int>& sub, double fit) {
    double dep = fit / 50.0;
    if (dep < 0.1) dep = 0.1;
    for (int f = 0; f < 20; f++) phero[f][sub[f]] += dep;
}

void runACO(int iterations) {
    vector<int> bestS(20, 1);
    double bestF = -1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<int>> ants(6);
        double fs[6];
        for (int a = 0; a < 6; a++) {
            ants[a] = antSubset();
            fs[a] = calc_fitness(ants[a]);
            if (fs[a] > bestF) { bestF = fs[a]; bestS = ants[a]; }
        }
        evaporate();
        for (int a = 0; a < 6; a++) deposit(ants[a], fs[a]);
    }
    vector<int> all20(20, 1);
    cout << "All 20 Features Acc: " << calcAcc(all20) << "% | Fitness: " << calc_fitness(all20) << "\n";
    cout << "ACO Best Subset:     ";
    for (int i = 0; i < 20; i++) cout << bestS[i];
    cout << "\nSelected Acc: " << calcAcc(bestS) << "% | Fitness: " << bestF << "\n";
}

int main() {
    for (int f = 0; f < 20; f++) { phero[f][0] = 1.0; phero[f][1] = 1.0; }
    runACO(25); // Run ACO
    return 0; // End program
}
