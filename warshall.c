#include <stdio.h>

#define V 4  // Number of vertices

// Function to implement Warshall's Algorithm
void warshall(int graph[V][V]) {
    int tc[V][V];

    // Initialize transitive closure matrix with original graph
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            tc[i][j] = graph[i][j];

    // Dynamic programming to compute reachability
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                tc[i][j] = tc[i][j] || (tc[i][k] && tc[k][j]);
            }
        }
    }

    // Print the transitive closure
    printf("Transitive closure matrix:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", tc[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Example graph (adjacency matrix)
    int graph[V][V] = {
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1},
        {0, 0, 0, 0}
    };

    warshall(graph);
    return 0;
}
