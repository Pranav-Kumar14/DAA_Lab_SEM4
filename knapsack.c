#include <stdio.h>

#define MAX_ITEMS 100  // Maximum number of items

// Structure to store the best subset
typedef struct {
    int selected[MAX_ITEMS];  // Array to store selected items (1 for included, 0 for excluded)
    int maxValue;             // Maximum value obtained
} KnapsackResult;

// Brute force knapsack function
void knapsack(int index, int capacity, int weights[], int values[], int n, int currentValue, int selected[], KnapsackResult *best) {
    // Base Case: If all items are considered
    if (index == n) {
        if (currentValue > best->maxValue) {
            best->maxValue = currentValue;
            for (int i = 0; i < n; i++) {
                best->selected[i] = selected[i];  // Store the best subset
            }
        }
        return;
    }

    // Case 1: Exclude the current item
    selected[index] = 0;
    knapsack(index + 1, capacity, weights, values, n, currentValue, selected, best);

    // Case 2: Include the current item (only if it fits)
    if (weights[index] <= capacity) {
        selected[index] = 1;
        knapsack(index + 1, capacity - weights[index], weights, values, n, currentValue + values[index], selected, best);
    }
}

int main() {
    int n = 4;  // Number of items
    int weights[] = {2, 3, 4, 5};  // Weights of items
    int values[] = {3, 4, 5, 6};   // Values of items
    int capacity = 5;  // Knapsack weight capacity

    KnapsackResult best = {{0}, 0};  // Initialize best result
    int selected[MAX_ITEMS] = {0};   // Array to track selected items

    // Start brute force knapsack
    knapsack(0, capacity, weights, values, n, 0, selected, &best);

    // Print the results
    printf("Maximum value in knapsack = %d\n", best.maxValue);
    printf("Items selected (indexing from 0): ");
    for (int i = 0; i < n; i++) {
        if (best.selected[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");

    return 0;
}
