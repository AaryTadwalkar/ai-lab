#include <iostream> // For console output
#include <vector>   // For pixel intensities
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
vector<int> img = {20,25,30,18, 22,190,210,200, 15,195,220,205, 28,24,185,215};
int candT[6] = {40, 80, 110, 140, 170, 200};
double phero[6] = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

double otsuVariance(int T) {
    double w0 = 0, w1 = 0, s0 = 0, s1 = 0;
    for (int i = 0; i < img.size(); i++) {
        if (img[i] <= T) { w0++; s0 += img[i]; }
        else             { w1++; s1 += img[i]; }
    }
    if (w0 == 0 || w1 == 0) return 0;
    double m0 = s0 / w0, m1 = s1 / w1;
    return (w0 / img.size()) * (w1 / img.size()) * (m0 - m1) * (m0 - m1);
}

void evaporate() {
    for (int i = 0; i < 6; i++) phero[i] *= 0.5;
}

void runACO(int iterations) {
    int bestT = 110;
    double bestV = -1;
    for (int it = 0; it < iterations; it++) {
        vector<double> scores(phero, phero + 6);
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int picks[4];
        double vals[4];
        for (int a = 0; a < 4; a++) {
            picks[a] = lottery(gen);
            vals[a] = otsuVariance(candT[picks[a]]);
            if (vals[a] > bestV) { bestV = vals[a]; bestT = candT[picks[a]]; }
        }
        evaporate();
        for (int a = 0; a < 4; a++) phero[picks[a]] += vals[a] / 1000.0;
    }
    cout << "ACO Optimal Threshold: " << bestT << " (Variance: " << bestV << ")\n";
    cout << "Segmented 4x4 Image:\n";
    for (int i = 0; i < 16; i++) {
        cout << (img[i] > bestT ? "1 " : "0 ");
        if (i % 4 == 3) cout << "\n";
    }
}

int main() {
    runACO(15); // Run ACO
    return 0; // End program
}
