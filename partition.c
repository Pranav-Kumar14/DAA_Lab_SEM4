#include <stdio.h>

#define MAX_N 20  // Limit the number of elements to avoid excessive computation

// Function to check if a subset sum equals half of totalSum and store the subset
int isPartitionPossible(int arr[], int n, int index, int subsetSum, int totalSum, int subset[], int *subsetSize) {
    // Base case: If subsetSum reaches half of totalSum, partition is possible
    if (subsetSum * 2 == totalSum) {
        return 1;
    }
    // If all elements are processed or subsetSum exceeds half of totalSum, return false
    if (index == n || subsetSum * 2 > totalSum) {
        return 0;
    }

    // Include current element in subset
    subset[*subsetSize] = arr[index];
    (*subsetSize)++;

    if (isPartitionPossible(arr, n, index + 1, subsetSum + arr[index], totalSum, subset, subsetSize)) {
        return 1;
    }

    // Backtrack: Remove last element and try excluding it
    (*subsetSize)--;
    return isPartitionPossible(arr, n, index + 1, subsetSum, totalSum, subset, subsetSize);
}

// Function to check if partitioning is possible and print the subsets
int canPartition(int arr[], int n) {
    int totalSum = 0;

    // Compute total sum of the array
    for (int i = 0; i < n; i++) {
        totalSum += arr[i];
    }

    // If totalSum is odd, partition is not possible
    if (totalSum % 2 != 0) {
        return 0;
    }

    int subset[MAX_N];  // Store one subset
    int subsetSize = 0;

    // Use brute-force recursion to check partitioning and find one subset
    if (isPartitionPossible(arr, n, 0, 0, totalSum, subset, &subsetSize)) {
        printf("Partition is possible.\n");

        // Print first subset
        printf("Subset 1: ");
        for (int i = 0; i < subsetSize; i++) {
            printf("%d ", subset[i]);
        }
        printf("\n");

        // Print second subset (remaining elements)
        printf("Subset 2: ");
        int subsetIndex = 0;
        for (int i = 0; i < n; i++) {
            if (subsetIndex < subsetSize && arr[i] == subset[subsetIndex]) {
                subsetIndex++;  // Skip elements already used in Subset 1
            } else {
                printf("%d ", arr[i]);
            }
        }
        printf("\n");

        return 1;
    }

    return 0;
}

int main() {
    int arr[] = {1, 5, 1, 5};  // Example input
    int n = sizeof(arr) / sizeof(arr[0]);

    if (!canPartition(arr, n)) {
        printf("Partition is not possible.\n");
    }

    return 0;
}
