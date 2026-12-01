#include <iostream>
#include <vector>
#include <algorithm> // For using the min() function

using namespace std;

// Function to find the minimum number of coins to make the target amount
int minCoinsDP(vector<int>& coins, int amount) {
    // Create a 1D DP array of size (amount + 1).
    // We initialize it with (amount + 1) which acts like "infinity" 
    // (since you can never need more than 'amount' coins if the smallest coin is 1).
    vector<int> dp(amount + 1, amount + 1);

    // Base case: 0 coins are needed to make an amount of 0
    dp[0] = 0;

    // Loop through every amount from 1 up to the target 'amount'
    for (int i = 1; i <= amount; i++) {
        
        // Try every coin denomination available
        for (int coin : coins) {
            
            // Check if the coin value is small enough to be used for current amount 'i'
            if (coin <= i) {
                // If we use this 'coin', we need 1 coin + the minimum coins 
                // needed for the remaining amount (i - coin).
                dp[i] = min(dp[i], 1 + dp[i - coin]);
            }
        }
    }

    // If dp[amount] is still greater than 'amount', it means the target 
    // cannot be made with the given coins. Return -1 in that case.
    return (dp[amount] > amount) ? -1 : dp[amount];
}

int main() {
    // Example coin denominations and target amount
    vector<int> coins = {1, 2, 5};
    int targetAmount = 11;

    int result = minCoinsDP(coins, targetAmount);

    if (result != -1) {
        cout << "Minimum coins required: " << result << endl;
    } else {
        cout << "Target amount cannot be formed with the given coins." << endl;
    }

    return 0;
}
