#include <iostream>  // For console output
#include <vector>    // For sensor coordinates
#include <algorithm> // For stable_sort
#include <cmath>     // For sqrt()
#include <cstdlib>   // For rand, srand
#include <ctime>     // For time(0)
using namespace std;

// Coverage % of 10x10 area by 4 sensors (sensing radius = 3.5)
double calc_coverage(vector<double> s) {
    int covered = 0;
    for (int x = 0; x < 10; x++) {
        for (int y = 0; y < 10; y++) {
            for (int k = 0; k < 4; k++) {
                double dx = x - s[2 * k];
                double dy = y - s[2 * k + 1];
                if (sqrt(dx * dx + dy * dy) <= 3.5) { covered++; break; }
            }
        }
    }
    return covered; // Percentage out of 100 points
}

vector<double> child_generate(vector<double> a, vector<double> b) {
    vector<double> c = a;
    for (int i = 4; i < 8; i++) c[i] = b[i]; // First 2 sensors from a, last 2 from b
    return c;
}

vector<double> mutate(vector<double> b) {
    int i = rand() % 8;
    b[i] = b[i] + (rand() % 5 - 2);
    if (b[i] < 0.0) b[i] = 0.0;
    if (b[i] > 9.0) b[i] = 9.0;
    return b;
}

bool cmpCov(vector<double> a, vector<double> b) {
    return calc_coverage(a) > calc_coverage(b);
}

void runGA(vector<vector<double>>& pop, int iterations) {
    int count = 0;
    while (count < iterations) {
        stable_sort(pop.begin(), pop.end(), cmpCov);
        vector<double> p1 = pop[0];
        vector<double> p2 = pop[1];

        vector<double> c1 = child_generate(p1, p2);
        vector<double> c2 = child_generate(p2, p1);
        c2 = mutate(c2);

        pop.push_back(c1);
        pop.push_back(c2);
        stable_sort(pop.begin(), pop.end(), cmpCov);
        pop.resize(4);
        count++;
    }
}

int main() {
    srand(time(0));
    vector<vector<double>> pop = {
        {1,1, 2,2, 3,3, 4,4}, {8,8, 7,7, 6,6, 5,5},
        {2,8, 8,2, 2,2, 7,7}, {1,5, 5,1, 9,5, 5,9}
    };

    runGA(pop, 30); // Run Genetic Algorithm
    cout << "Optimized Sensor Placement (Coverage: " << calc_coverage(pop[0]) << "%):\n";
    for (int k = 0; k < 4; k++) {
        cout << "Sensor " << k + 1 << " -> (" << pop[0][2 * k] << ", " << pop[0][2 * k + 1] << ")\n";
    }
    return 0; // End program
}
