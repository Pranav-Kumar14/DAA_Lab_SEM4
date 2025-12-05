#include <stdio.h>

// -------- Comparison Counting Sort --------
void comparisonCountingSort(int A[], int n, int S[]) {
    int Count[n];

    // Initialize Count array to 0
    for (int i = 0; i < n; i++) {
        Count[i] = 0;
    }

    // Count comparisons
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (A[i] < A[j]) {
                Count[j]++;
            } else {
                Count[i]++;
            }
        }
    }

    // Assign to sorted array
    for (int i = 0; i < n; i++) {
        S[Count[i]] = A[i];
    }
}

// -------- Distribution Counting Sort --------
void distributionCountingSort(int A[], int n, int l, int u, int S[]) {
    int k = u - l + 1;
    int D[k];

    // Initialize frequency counts
    for (int j = 0; j < k; j++) {
        D[j] = 0;
    }

    // Count frequencies
    for (int i = 0; i < n; i++) {
        D[A[i] - l]++;
    }

    // Compute cumulative counts
    for (int j = 1; j < k; j++) {
        D[j] = D[j - 1] + D[j];
    }

    // Distribute values to output array
    for (int i = n - 1; i >= 0; i--) {
        int j = A[i] - l;
        S[D[j] - 1] = A[i];
        D[j]--;
    }
}

// -------- Main Function --------
int main() {
    // Sample input
    int A[] = {5, 2, 9, 1, 5, 6};
    int n = sizeof(A) / sizeof(A[0]);
    int S[n];

    // ------- Choose One --------

    // --- Comparison Counting Sort ---
    printf("Using Comparison Counting Sort:\n");
    comparisonCountingSort(A, n, S);

    /*
    // --- Distribution Counting Sort ---
    printf("Using Distribution Counting Sort:\n");
    int l = 1, u = 9;  // Min and max values in A
    distributionCountingSort(A, n, l, u, S);
    */

    // Print result
    for (int i = 0; i < n; i++) {
        printf("%d ", S[i]);
    }

    return 0;
}
