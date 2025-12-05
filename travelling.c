#include <stdio.h>
#include <limits.h>

#define MAX_NODES 10
#define INF 99999

int minCost = INF;
int bestPath[MAX_NODES];

void tsp(int graph[MAX_NODES][MAX_NODES], int visited[], int currentPos, int n, int count, int cost, int startPos, int path[]) {
    if (count == n && graph[currentPos][startPos]) {
        cost += graph[currentPos][startPos];
        if (cost < minCost) {
            minCost = cost;
            for (int i = 0; i < n; i++) {
                bestPath[i] = path[i];
            }
            bestPath[n] = startPos;
        }
        return;
    }

    for (int i = 0; i < n; i++) {
        if (!visited[i] && graph[currentPos][i]) {
            visited[i] = 1;
            path[count] = i;
            tsp(graph, visited, i, n, count + 1, cost + graph[currentPos][i], startPos, path);
            visited[i] = 0;
        }
    }
}

int main() {
    int n = 4;
    int graph[MAX_NODES][MAX_NODES] = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    int visited[MAX_NODES] = {0};
    int path[MAX_NODES];
    path[0] = 0;
    visited[0] = 1;  

    tsp(graph, visited, 0, n, 1, 0, 0, path);

    printf("Minimum cost of TSP: %d\n", minCost);
    printf("Optimal Path: ");
    for (int i = 0; i <= n; i++) {
        printf("%d ", bestPath[i]);
    }
    printf("\n");

    return 0;
}
