#include <iostream> // For console output
#include <vector>   // For pixel intensities
#include <cstdlib>  // For rand, srand
#include <ctime>    // For time(0)
using namespace std;

vector<int> img = {20,25,30,18, 22,190,210,200, 15,195,220,205, 28,24,185,215};
double rand01() { return (double)rand() / RAND_MAX; }

double bound(double val, double lo, double hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

// Otsu's between-class variance for intensity threshold T (maximize)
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

void runPSO(int P, int iterations) {
    vector<double> pos(P), vel(P, 0.0), pBest(P), pBestVal(P);
    double gBest = 128, gBestVal = -1;

    for (int i = 0; i < P; i++) {
        pos[i] = 1 + rand() % 254;
        pBest[i] = pos[i];
        pBestVal[i] = otsuVariance((int)pos[i]);
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }

    for (int it = 0; it < iterations; it++) {
        for (int i = 0; i < P; i++) {
            vel[i] = 0.5 * vel[i] + 1.5 * rand01() * (pBest[i] - pos[i]) + 1.5 * rand01() * (gBest - pos[i]);
            pos[i] = bound(pos[i] + vel[i], 1.0, 254.0);
            double v = otsuVariance((int)pos[i]);
            if (v > pBestVal[i]) { pBestVal[i] = v; pBest[i] = pos[i]; }
            if (v > gBestVal) { gBestVal = v; gBest = pos[i]; }
        }
    }

    int T = (int)gBest;
    cout << "Optimal Otsu Threshold (PSO): " << T << " (Variance: " << gBestVal << ")\n";
    cout << "Segmented 4x4 Image:\n";
    for (int i = 0; i < 16; i++) {
        cout << (img[i] > T ? "1 " : "0 ");
        if (i % 4 == 3) cout << "\n";
    }
}

int main() {
    srand(time(0));
    runPSO(6, 30); // 6 particles, 30 iterations
    return 0; // End program
}
