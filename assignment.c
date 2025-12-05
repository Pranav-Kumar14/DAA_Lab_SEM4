#include <stdio.h>

#define N 4  // Number of workers and tasks
#define INF 99999
int minCost = INF;
int bestAssignment[N];

// Function to calculate total cost for a given assignment
int calculateCost(int costMatrix[N][N], int assignment[N]) {
    int totalCost = 0;
    for (int i = 0; i < N; i++) {
        totalCost += costMatrix[i][assignment[i]];
    }
    return totalCost;
}

// Function to generate all permutations of assignments
void findMinCost(int costMatrix[N][N], int assignment[N], int used[N], int level) {
    if (level == N) {  // All tasks are assigned
        int currentCost = calculateCost(costMatrix, assignment);
        if (currentCost < minCost) {
            minCost = currentCost;
            for (int i = 0; i < N; i++) {
                bestAssignment[i] = assignment[i];
            }
        }
        return;
    }

    for (int i = 0; i < N; i++) {
        if (!used[i]) {  // If task i is not assigned
            used[i] = 1;
            assignment[level] = i;
            findMinCost(costMatrix, assignment, used, level + 1);
            used[i] = 0;  // Backtrack
        }
    }
}

int main() {
    int costMatrix[N][N] = {
        {9, 2, 7, 8},
        {6, 4, 3, 7},
        {5, 8, 1, 8},
        {7, 6, 9, 4}
    };

    int assignment[N];  // Stores current assignment
    int used[N] = {0};  // Used tasks tracker

    findMinCost(costMatrix, assignment, used, 0);

    printf("Minimum Cost: %d\n", minCost);
    printf("Best Assignment:\n");
    for (int i = 0; i < N; i++) {
        printf("Worker %d -> Task %d\n", i, bestAssignment[i]);
    }

    return 0;
}
