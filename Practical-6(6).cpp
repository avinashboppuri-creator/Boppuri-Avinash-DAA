#include <iostream>
#include <vector>
#include <climits> 

using namespace std;

int matrixChainOrder(vector<int>& dims) {
    
    int n = dims.size() - 1;
   
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    for (int len = 2; len <= n; len++) {
        
        for (int i = 1; i <= n - len + 1; i++) {
            
            int j = i + len - 1;
            
            dp[i][j] = INT_MAX;

            for (int k = i; k < j; k++) {
                
                int cost = dp[i][k] + dp[k + 1][j] + (dims[i - 1] * dims[k] * dims[j]);

                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                }
            }
        }
    }

    return dp[1][n];
}

int main() {
    
    vector<int> dimensions = {10, 20, 30, 40, 30};

    int minOperations = matrixChainOrder(dimensions);

    cout << "Minimum number of multiplications is: " << minOperations << endl;

    return 0;
}
