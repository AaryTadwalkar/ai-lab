#include <iostream> // For console output
#include <vector>   // For tower selection
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
int cov[6]  = {28, 22, 30, 18, 25, 20};
int cost[6] = {15, 10, 18, 8,  14, 11};
double phero[6][2]; // [tower][0=skip, 1=install]

double calc_fitness(vector<int>& s) {
    int totalCov = 0, totalCost = 0;
    for (int i = 0; i < 6; i++) {
        if (s[i] == 1) { totalCov += cov[i]; totalCost += cost[i]; }
    }
    if (totalCov > 100) totalCov = 100;
    return totalCov - 0.8 * totalCost;
}

vector<int> antPlan() {
    vector<int> plan(6, 0);
    for (int t = 0; t < 6; t++) {
        vector<double> scores = {phero[t][0], phero[t][1]};
        discrete_distribution<> lottery(scores.begin(), scores.end());
        plan[t] = lottery(gen);
    }
    return plan;
}

void evaporate() {
    for (int t = 0; t < 6; t++) { phero[t][0] *= 0.5; phero[t][1] *= 0.5; }
}

void deposit(vector<int>& plan, double fit) {
    double dep = fit / 20.0;
    if (dep < 0.1) dep = 0.1;
    for (int t = 0; t < 6; t++) phero[t][plan[t]] += dep;
}

void runACO(int iterations) {
    vector<int> bestS(6, 0);
    double bestF = -1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<int>> ants(6);
        double fs[6];
        for (int a = 0; a < 6; a++) {
            ants[a] = antPlan();
            fs[a] = calc_fitness(ants[a]);
            if (fs[a] > bestF) { bestF = fs[a]; bestS = ants[a]; }
        }
        evaporate();
        for (int a = 0; a < 6; a++) deposit(ants[a], fs[a]);
    }
    int totC = 0, totCost = 0;
    cout << "ACO Selected Telecom Towers: ";
    for (int i = 0; i < 6; i++) {
        if (bestS[i] == 1) { cout << "T" << i + 1 << " "; totC += cov[i]; totCost += cost[i]; }
    }
    if (totC > 100) totC = 100;
    cout << "\nCoverage: " << totC << "% | Installation Cost: " << totCost << "\n";
}

int main() {
    for (int t = 0; t < 6; t++) { phero[t][0] = 1.0; phero[t][1] = 1.0; }
    runACO(20); // Run ACO
    return 0; // End program
}
