#include <stdio.h>

// Utility function to get max of two integers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// 0/1 Knapsack DP with item tracking
int knapsack(int W, int wt[], int val[], int n) {
    int dp[n + 1][W + 1];

    // Build dp[][] table
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (wt[i - 1] <= w)
                dp[i][w] = max(val[i - 1] + dp[i - 1][w - wt[i - 1]], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    // Find out which items are included
    int res = dp[n][W];
    printf("Maximum value in knapsack = %d\n", res);

    printf("Items selected (0-based index):\n");
    int w = W;
    for (int i = n; i > 0 && res > 0; i--) {
        if (res != dp[i - 1][w]) {
            printf("Item %d (value = %d, weight = %d)\n", i - 1, val[i - 1], wt[i - 1]);
            res -= val[i - 1];
            w -= wt[i - 1];
        }
    }

    return dp[n][W];
}

int main() {
    int val[] = {60, 100, 120};  // values
    int wt[] = {10, 20, 30};     // weights
    int W = 50;                  // knapsack capacity
    int n = sizeof(val) / sizeof(val[0]);

    knapsack(W, wt, val, n);

    return 0;
}
