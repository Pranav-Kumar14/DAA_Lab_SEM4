#include <stdio.h>
#include <string.h>

#define MAX 100

int dp[MAX][MAX];      // Memoization table
int keep[MAX][MAX];    // To keep track of item inclusion

// Function to get the maximum of two numbers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Recursive knapsack with memoization
int knapsack(int W, int wt[], int val[], int n) {
    // Base Case
    if (n == 0 || W == 0)
        return 0;

    // If result already computed
    if (dp[n][W] != -1)
        return dp[n][W];

    // If weight of the nth item is more than knapsack capacity
    if (wt[n - 1] > W) {
        keep[n][W] = 0;
        return dp[n][W] = knapsack(W, wt, val, n - 1);
    }

    // Consider both including and not including the item
    int included = val[n - 1] + knapsack(W - wt[n - 1], wt, val, n - 1);
    int excluded = knapsack(W, wt, val, n - 1);

    if (included > excluded) {
        keep[n][W] = 1;
        return dp[n][W] = included;
    } else {
        keep[n][W] = 0;
        return dp[n][W] = excluded;
    }
}

// Function to print selected items
void printSelectedItems(int W, int wt[], int val[], int n) {
    printf("Items selected (0-based index):\n");
    for (int i = n; i > 0; i--) {
        if (keep[i][W]) {
            printf("Item %d (value = %d, weight = %d)\n", i - 1, val[i - 1], wt[i - 1]);
            W -= wt[i - 1];
        }
    }
}

int main() {
    int val[] = {60, 100, 120};  // values
    int wt[] = {10, 20, 30};     // weights
    int W = 50;                  // knapsack capacity
    int n = sizeof(val) / sizeof(val[0]);

    // Initialize memoization table with -1
    memset(dp, -1, sizeof(dp));
    memset(keep, 0, sizeof(keep));

    int maxValue = knapsack(W, wt, val, n);
    printf("Maximum value in knapsack = %d\n", maxValue);

    printSelectedItems(W, wt, val, n);

    return 0;
}
