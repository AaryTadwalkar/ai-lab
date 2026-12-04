#include <iostream> // For console output
#include <vector>   // For matrices and routes
#include <random>   // For mt19937 & discrete_distribution lottery
using namespace std;

mt19937 gen(random_device{}()); // Random engine for lottery
int N = 11;                     // 0=Warehouse, 1..10=Customers
int distM[11][11];
double phero[11][11];

int getDist(vector<int>& r) {
    int sum = 0, prev = 0;
    for (int i = 0; i < r.size(); i++) { sum += distM[prev][r[i]]; prev = r[i]; }
    return sum + distM[prev][0];
}

vector<int> antRoute() {
    vector<int> route, avail = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int curr = 0;
    while (!avail.empty()) {
        vector<double> scores;
        for (int i = 0; i < avail.size(); i++) {
            int nxt = avail[i];
            scores.push_back(phero[curr][nxt] / distM[curr][nxt]);
        }
        discrete_distribution<> lottery(scores.begin(), scores.end());
        int pick = lottery(gen);           // Spin lottery
        route.push_back(avail[pick]);
        curr = avail[pick];
        avail.erase(avail.begin() + pick); // Remove visited customer
    }
    return route;
}

void evaporate() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) phero[i][j] *= 0.5;
}

void deposit(vector<int>& r, double amt) {
    int prev = 0;
    for (int i = 0; i < r.size(); i++) {
        int curr = r[i];
        phero[prev][curr] += amt;
        phero[curr][prev] += amt;
        prev = curr;
    }
    phero[prev][0] += amt;
    phero[0][prev] += amt;
}

void runACO(int iterations) {
    vector<int> bestR;
    int bestD = 1e9;
    for (int it = 1; it <= iterations; it++) {
        vector<vector<int>> ants(4);
        int ds[4];
        for (int a = 0; a < 4; a++) {
            ants[a] = antRoute();
            ds[a] = getDist(ants[a]);
            if (ds[a] < bestD) { bestD = ds[a]; bestR = ants[a]; }
        }
        evaporate();
        for (int a = 0; a < 4; a++) deposit(ants[a], 100.0 / ds[a]);
        cout << "Iter " << it << " | Best Dist: " << bestD << " | " << string(bestD / 10, '*') << "\n";
    }
    cout << "\nOptimal ACO Route: W -> ";
    for (int i = 0; i < bestR.size(); i++) cout << "C" << bestR[i] << " -> ";
    cout << "W (Min Dist: " << bestD << ")\n";
}

int main() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            distM[i][j] = (i == j) ? 0 : 10 + ((i * 3 + j * 7) % 20);
            phero[i][j] = 1.0;
        }
    runACO(20); // Execute ACO for 20 iterations
    return 0; // End program
}
