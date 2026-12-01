#include <iostream>
#include <vector>
#include <algorithm> 

using namespace std;

int knapsackDP(int capacity, vector<int>& weights, vector<int>& values, int n) {
   
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    for (int i = 1; i <= n; i++) {
      
        for (int w = 1; w <= capacity; w++) {
            
            int currentWeight = weights[i - 1];
            int currentValue = values[i - 1];

            if (currentWeight <= w) {
                
                int includeItem = currentValue + dp[i - 1][w - currentWeight];
                
                int excludeItem = dp[i - 1][w];

                dp[i][w] = max(includeItem, excludeItem);
            } 
            else {
               
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    return dp[n][capacity];
}

int main() {
  
    vector<int> values = {60, 100, 120};
    vector<int> weights = {10, 20, 30};
    int bagCapacity = 50;
    int totalItems = values.size();

    int maxProfit = knapsackDP(bagCapacity, weights, values, totalItems);

    cout << "Maximum value that can be put in the knapsack: " << maxProfit << endl;

    return 0;
}
