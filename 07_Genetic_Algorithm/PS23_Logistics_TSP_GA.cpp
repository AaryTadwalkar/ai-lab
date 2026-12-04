#include <iostream>  // For console output
#include <vector>    // For distance matrix & population
#include <string>    // For route chromosomes
#include <algorithm> // For stable_sort, swap
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

// 11x11 distance matrix: A(0)=Warehouse, B..K(1..10)=10 Customers
vector<vector<int>> dist = {
    {0,12,18,25,30,15,22,28,19,24,16}, {12,0,14,20,26,17,21,29,15,23,19},
    {18,14,0,16,22,24,15,21,27,18,25}, {25,20,16,0,13,28,19,17,23,26,30},
    {30,26,22,13,0,25,23,14,20,19,27}, {15,17,24,28,25,0,16,22,18,29,14},
    {22,21,15,19,23,16,0,15,24,20,26}, {28,29,21,17,14,22,15,0,16,21,25},
    {19,15,27,23,20,18,24,16,0,14,22}, {24,23,18,26,19,29,20,21,14,0,17},
    {16,19,25,30,27,14,26,25,22,17,0}
};

// Step 1: Fitness = total route distance A -> 10 customers -> A
int calc_dist(string path) {
    int total = 0;
    int prev = 0; // Start at Warehouse 'A'
    for (int i = 0; i < path.size(); i++) {
        int curr = path[i] - 'A';
        total += dist[prev][curr];
        prev = curr;
    }
    total += dist[prev][0]; // Return to Warehouse 'A'
    return total;
}

// Step 2: Order-preserving crossover (first 5 cities of a + missing from b)
string child_generate(string a, string b) {
    string child = a.substr(0, 5);
    for (int i = 0; i < b.size(); i++) {
        if (child.find(b[i]) == string::npos) child += b[i];
    }
    return child;
}

// Step 3: Swap mutation (swap 2 random customer positions)
string mutate(string b) {
    int i = rand() % b.size();
    int j = rand() % b.size();
    swap(b[i], b[j]);
    return b;
}

// Helper comparator for sorting routes by shortest distance
bool cmpRoute(string a, string b) {
    return calc_dist(a) < calc_dist(b);
}

// Step 4: Main Genetic Algorithm loop
void runGA(vector<string>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpRoute); // Rank population
        string p1 = pop[0]; // Shortest parent
        string p2 = pop[1]; // Second shortest parent

        string c1 = child_generate(p1, p2); // Crossover p1 + p2
        string c2 = child_generate(p2, p1); // Crossover p2 + p1
        c2 = mutate(c2);                    // Mutate second child

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpRoute); // Re-rank all 8
        pop.resize(6);                                 // Keep best 6

        count++;
        int bestD = calc_dist(pop[0]);
        cout << "Gen " << count << " | Dist: " << bestD << " | " << string(bestD / 10, '*') << "\n";
    }
}

int main() {
    srand(time(0));
    string base = "BCDEFGHIJK";
    vector<string> pop; // Initial population of 6 random routes
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 10; j++) swap(base[j], base[rand() % 10]);
        pop.push_back(base);
    }

    runGA(pop, 20); // Execute Genetic Algorithm
    cout << "\nBest Route: A -> " << pop[0] << " -> A (Min Dist: " << calc_dist(pop[0]) << ")\n";
    return 0; // End program
}
