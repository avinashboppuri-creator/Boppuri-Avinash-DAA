#include <iostream>
#include <vector>
#include <algorithm> // For using min()
#include <climits>   // For using INT_MAX

using namespace std;

const int INF = 1e9; // Represents no direct path or infinity

// Recursive DP function to find the shortest tour
// mask: binary representation of visited cities (e.g., 0101 means cities 0 and 2 are visited)
// currentCity: the city the salesman is currently standing in
int solveTSP(int mask, int currentCity, vector<vector<int>>& dist, vector<vector<int>>& dp, int N) {
    // Base Case: If all cities have been visited (all N bits in mask are 1)
    // Example for N = 4: (1 << 4) - 1 = 16 - 1 = 15 (which is 1111 in binary)
    if (mask == (1 << N) - 1) {
        // Return the cost to travel from the current city back to starting city (0)
        return dist[currentCity][0];
    }

    // If we have already solved this exact state, return the saved answer
    if (dp[mask][currentCity] != -1) {
        return dp[mask][currentCity];
    }

    int minCost = INF;

    // Try travelling to every unvisited city 'nextCity'
    for (int nextCity = 0; nextCity < N; nextCity++) {
        
        // Check if the bit at 'nextCity' is 0 (meaning not yet visited)
        if ((mask & (1 << nextCity)) == 0) {
            
            // Mark 'nextCity' as visited by turning its bit to 1: (mask | (1 << nextCity))
            int newMask = mask | (1 << nextCity);
            
            // Cost = distance to nextCity + best cost from nextCity onward
            int cost = dist[currentCity][nextCity] + solveTSP(newMask, nextCity, dist, dp, N);
            
            // Keep the minimum cost route
            minCost = min(minCost, cost);
        }
    }

    // Save and return the result in the DP table
    return dp[mask][currentCity] = minCost;
}

int main() {
    int N = 4; // Number of cities (0, 1, 2, 3)

    // Distance matrix between cities
    // dist[i][j] is the travel cost from city 'i' to city 'j'
    vector<vector<int>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    // DP table of size (2^N) x N, initialized with -1 (uncomputed)
    vector<vector<int>> dp(1 << N, vector<int>(N, -1));

    // Start at city 0, so initial mask is 1 (binary 0001, meaning only city 0 is visited)
    int shortestTour = solveTSP(1, 0, dist, dp, N);

    cout << "Minimum Travelling Salesman tour cost: " << shortestTour << endl;

    return 0;
}
