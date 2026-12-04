#include <iostream> // For console output
#include <vector>   // For tourist routes
#include <random>   // For lottery
using namespace std;

mt19937 gen(random_device{}());
int N = 9; // 0=Hotel, 1..8=Tourist attractions
int distM[9][9];
double phero[9][9];

int getDist(vector<int>& r) {
    int sum = 0, prev = 0;
    for (int i = 0; i < r.size(); i++) { sum += distM[prev][r[i]]; prev = r[i]; }
    return sum + distM[prev][0];
}

vector<int> antRoute() {
    vector<int> route, avail = {1, 2, 3, 4, 5, 6, 7, 8};
    int curr = 0;
    while (!avail.empty()) {
        vector<double> scores;
        for (int i = 0; i < avail.size(); i++) scores.push_back(phero[curr][avail[i]] / distM[curr][avail[i]]);
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int pick = lottery(gen);
        route.push_back(avail[pick]);
        curr = avail[pick];
        avail.erase(avail.begin() + pick);
    }
    return route;
}

void evaporate() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) phero[i][j] *= 0.5;
}

void deposit(vector<int>& r, double amt) {
    int prev = 0;
    for (int i = 0; i < r.size(); i++) { phero[prev][r[i]] += amt; prev = r[i]; }
    phero[prev][0] += amt;
}

void runACO(int iterations) {
    vector<int> bestR;
    int bestD = 1e9;
    for (int it = 0; it < iterations; it++) {
        vector<vector<int>> ants(4);
        int ds[4];
        for (int a = 0; a < 4; a++) {
            ants[a] = antRoute();
            ds[a] = getDist(ants[a]);
            if (ds[a] < bestD) { bestD = ds[a]; bestR = ants[a]; }
        }
        evaporate();
        for (int a = 0; a < 4; a++) deposit(ants[a], 100.0 / ds[a]);
    }
    cout << "Optimized Tourist Itinerary (ACO): Hotel -> ";
    for (int i = 0; i < bestR.size(); i++) cout << "Spot" << bestR[i] << " -> ";
    cout << "Hotel (Total Distance: " << bestD << " km)\n";
}

int main() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            distM[i][j] = (i == j) ? 0 : 4 + ((i * 5 + j * 3) % 15);
            phero[i][j] = 1.0;
        }
    runACO(20); // Run ACO
    return 0; // End program
}
