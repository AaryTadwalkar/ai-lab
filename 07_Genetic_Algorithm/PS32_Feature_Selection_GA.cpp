#include <iostream>  // For console output
#include <vector>    // For population
#include <string>    // For 20-bit binary strings
#include <algorithm> // For stable_sort
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

// Accuracy contribution of each of the 20 features (+ useful, 0 irrelevant, - noisy)
double weights[20] = {6,0,5.5,-1,4.5,0,7,-0.5,0,5, -1,6.5,0,0,4,-0.5,5,0,-1,3.5};

double calc_acc(string ch) {
    double acc = 50.0; // Base accuracy
    for (int i = 0; i < 20; i++) {
        if (ch[i] == '1') acc += weights[i];
    }
    return acc;
}

// Fitness = accuracy minus small penalty per selected feature
double calc_fitness(string ch) {
    int ones = 0;
    for (int i = 0; i < 20; i++) if (ch[i] == '1') ones++;
    return calc_acc(ch) - 0.5 * ones;
}

string child_generate(string a, string b) {
    return a.substr(0, 10) + b.substr(10); // Single-point crossover
}

string mutate(string b) {
    int idx = rand() % 20;
    if (b[idx] == '1') b[idx] = '0';
    else b[idx] = '1';
    return b;
}

bool cmpHigher(string a, string b) {
    return calc_fitness(a) > calc_fitness(b); // Maximize fitness
}

void runGA(vector<string>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpHigher);
        string p1 = pop[0];
        string p2 = pop[1];

        string c1 = child_generate(p1, p2);
        string c2 = child_generate(p2, p1);
        c2 = mutate(c2);

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpHigher);
        pop.resize(4);
        count++;
    }
}

int main() {
    srand(time(0));
    vector<string> pop = {
        "11001010101010101010", "01100110011001100110",
        "10101010101010101010", "00110011001100110011"
    };

    runGA(pop, 30); // Run Genetic Algorithm
    string all20(20, '1');
    cout << "All 20 Features -> Acc: " << calc_acc(all20) << "% | Fitness: " << calc_fitness(all20) << "\n";
    cout << "Optimal Subset  -> " << pop[0] << "\n";
    cout << "Selected Acc: " << calc_acc(pop[0]) << "% | Fitness: " << calc_fitness(pop[0]) << "\n";
    return 0; // End program
}
