#include <stdio.h>

#define MAX_NODES 10
#define INF 99999  

void initMatrix(int matrix[MAX_NODES][MAX_NODES], int nodes) {
    for (int i = 0; i < nodes; i++)
        for (int j = 0; j < nodes; j++)
            matrix[i][j] = 0;
}

void addEdgeMatrix(int matrix[MAX_NODES][MAX_NODES], int u, int v, int weight) {
    matrix[u][v] = weight; 
}

void printMatrix(int matrix[MAX_NODES][MAX_NODES], int nodes) {
    printf("\nWeighted Adjacency Matrix (Directed Graph):\n");
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void BFS(int matrix[MAX_NODES][MAX_NODES], int nodes, int startVertex) {
    int visited[MAX_NODES] = {0};
    int queue[MAX_NODES], front = 0, rear = 0;

    visited[startVertex] = 1;
    queue[rear++] = startVertex;

    printf("\nBFS Traversal: ");

    while (front < rear) {
        int currentVertex = queue[front++];
        printf("%d ", currentVertex);

        for (int i = 0; i < nodes; i++) {
            if (matrix[currentVertex][i] != 0 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}

void DFSUtil(int matrix[MAX_NODES][MAX_NODES], int nodes, int vertex, int visited[]) {
    visited[vertex] = 1;
    printf("%d ", vertex);

    for (int i = 0; i < nodes; i++) {
        if (matrix[vertex][i] != 0 && !visited[i]) {
            DFSUtil(matrix, nodes, i, visited);
        }
    }
}

void DFS(int matrix[MAX_NODES][MAX_NODES], int nodes, int startVertex) {
    int visited[MAX_NODES] = {0};
    printf("\nDFS Traversal: ");
    DFSUtil(matrix, nodes, startVertex, visited);
    printf("\n");
}

// DFS-Based Topological Sorting
void topologicalSortDFSUtil(int matrix[MAX_NODES][MAX_NODES], int nodes, int v, int visited[], int stack[], int *stackIndex) {
    visited[v] = 1;

    for (int i = 0; i < nodes; i++) {
        if (matrix[v][i] != 0 && !visited[i]) {
            topologicalSortDFSUtil(matrix, nodes, i, visited, stack, stackIndex);
        }
    }

    stack[(*stackIndex)++] = v;
}

void topologicalSortDFS(int matrix[MAX_NODES][MAX_NODES], int nodes) {
    int visited[MAX_NODES] = {0}, stack[MAX_NODES], stackIndex = 0;

    for (int i = 0; i < nodes; i++) {
        if (!visited[i]) {
            topologicalSortDFSUtil(matrix, nodes, i, visited, stack, &stackIndex);
        }
    }

    printf("\nTopological Sort (DFS Method): ");
    for (int i = stackIndex - 1; i >= 0; i--) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}

// Source Removal (Kahn's Algorithm)
void topologicalSortKahn(int matrix[MAX_NODES][MAX_NODES], int nodes) {
    int inDegree[MAX_NODES] = {0}, queue[MAX_NODES], front = 0, rear = 0;
    
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            if (matrix[i][j] != 0) {
                inDegree[j]++;
            }
        }
    }

    for (int i = 0; i < nodes; i++) {
        if (inDegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    printf("\nTopological Sort (Kahn's Algorithm): ");
    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        for (int i = 0; i < nodes; i++) {
            if (matrix[current][i] != 0) {
                inDegree[i]--;
                if (inDegree[i] == 0) {
                    queue[rear++] = i;
                }
            }
        }
    }
    printf("\n");
}

int main() {
    int nodes = 6;
    int matrix[MAX_NODES][MAX_NODES];

    initMatrix(matrix, nodes);

    addEdgeMatrix(matrix, 5, 2, 1);
    addEdgeMatrix(matrix, 5, 0, 1);
    addEdgeMatrix(matrix, 4, 0, 1);
    addEdgeMatrix(matrix, 4, 1, 1);
    addEdgeMatrix(matrix, 2, 3, 1);
    addEdgeMatrix(matrix, 3, 1, 1);

    printMatrix(matrix, nodes);

    BFS(matrix, nodes, 5);
    DFS(matrix, nodes, 5);

    topologicalSortDFS(matrix, nodes);
    topologicalSortKahn(matrix, nodes);

    return 0;
}
