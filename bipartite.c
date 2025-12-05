#include <stdio.h>
#include <stdbool.h>

#define MAX_NODES 100

// Function to check if a graph is bipartite using BFS
bool isBipartite(int graph[MAX_NODES][MAX_NODES], int nodes, int start) {
    int color[MAX_NODES];  // Array to store colors (-1: uncolored, 0, 1: two colors)
    for (int i = 0; i < nodes; i++)
        color[i] = -1;  // Initialize all nodes as uncolored

    int queue[MAX_NODES], front = 0, rear = 0;
    
    color[start] = 0;  // Start node is colored 0
    queue[rear++] = start;

    while (front < rear) {
        int u = queue[front++];

        for (int v = 0; v < nodes; v++) {
            if (graph[u][v]) {  // If there is an edge (u, v)
                if (color[v] == -1) {  // If not colored, color with opposite color
                    color[v] = 1 - color[u];
                    queue[rear++] = v;
                } 
                else if (color[v] == color[u]) {  // If adjacent has the same color, not bipartite
                    return false;
                }
            }
        }
    }
    return true;
}

int main() {
    int nodes, edges;
    printf("Enter number of nodes and edges: ");
    scanf("%d %d", &nodes, &edges);

    int graph[MAX_NODES][MAX_NODES] = {0};  // Adjacency matrix

    printf("Enter edges (u v):\n");
    for (int i = 0; i < edges; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;  // Since it's an undirected graph
    }

    if (isBipartite(graph, nodes, 0))
        printf("The graph is Bipartite.\n");
    else
        printf("The graph is NOT Bipartite.\n");

    return 0;
}
