#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 10  

typedef struct Node {
    int vertex;
    int weight;
    struct Node* next;
} Node;

typedef struct Graph {
    int numVertices;
    Node* adjLists[MAX_NODES];
} Graph;

Graph* createGraph(int vertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numVertices = vertices;

    for (int i = 0; i < vertices; i++)
        graph->adjLists[i] = NULL;

    return graph;
}

Node* createNode(int vertex, int weight) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = vertex;
    newNode->weight = weight;
    newNode->next = NULL;
    return newNode;
}

void addEdgeList(Graph* graph, int u, int v, int weight) {
    Node* newNode = createNode(v, weight);
    
    if (graph->adjLists[u] == NULL) {
        graph->adjLists[u] = newNode;
    } else {
        Node* temp = graph->adjLists[u];
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
    }
}

void printGraph(Graph* graph) {
    printf("\nWeighted Adjacency List (Directed Graph):\n");
    for (int i = 0; i < graph->numVertices; i++) {
        Node* temp = graph->adjLists[i];
        printf("%d -> ", i);
        while (temp) {
            printf("(%d, %d) ", temp->vertex, temp->weight);
            temp = temp->next;
        }
        printf("\n");
    }
}

void BFS(Graph* graph, int startVertex) {
    int visited[MAX_NODES] = {0};
    int queue[MAX_NODES], front = 0, rear = 0;

    visited[startVertex] = 1;
    queue[rear++] = startVertex;

    printf("\nBFS Traversal: ");

    while (front < rear) {
        int currentVertex = queue[front++];
        printf("%d ", currentVertex);

        Node* temp = graph->adjLists[currentVertex];
        while (temp) {
            int adjVertex = temp->vertex;
            if (!visited[adjVertex]) {
                visited[adjVertex] = 1;
                queue[rear++] = adjVertex;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

void DFSUtil(Graph* graph, int vertex, int visited[]) {
    visited[vertex] = 1;
    printf("%d ", vertex);

    Node* temp = graph->adjLists[vertex];
    while (temp) {
        int adjVertex = temp->vertex;
        if (!visited[adjVertex]) {
            DFSUtil(graph, adjVertex, visited);
        }
        temp = temp->next;
    }
}

void DFS(Graph* graph, int startVertex) {
    int visited[MAX_NODES] = {0};
    printf("\nDFS Traversal: ");
    DFSUtil(graph, startVertex, visited);
    printf("\n");
}

// DFS-Based Topological Sorting
void topologicalSortDFSUtil(Graph* graph, int vertex, int visited[], int stack[], int *stackIndex) {
    visited[vertex] = 1;

    Node* temp = graph->adjLists[vertex];
    while (temp) {
        int adjVertex = temp->vertex;
        if (!visited[adjVertex]) {
            topologicalSortDFSUtil(graph, adjVertex, visited, stack, stackIndex);
        }
        temp = temp->next;
    }

    stack[(*stackIndex)++] = vertex;
}

void topologicalSortDFS(Graph* graph) {
    int visited[MAX_NODES] = {0}, stack[MAX_NODES], stackIndex = 0;

    for (int i = 0; i < graph->numVertices; i++) {
        if (!visited[i]) {
            topologicalSortDFSUtil(graph, i, visited, stack, &stackIndex);
        }
    }

    printf("\nTopological Sort (DFS Method): ");
    for (int i = stackIndex - 1; i >= 0; i--) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}

// Source Removal (Kahn's Algorithm)
void topologicalSortKahn(Graph* graph) {
    int inDegree[MAX_NODES] = {0}, queue[MAX_NODES], front = 0, rear = 0;
    
    // Compute in-degree of all vertices
    for (int i = 0; i < graph->numVertices; i++) {
        Node* temp = graph->adjLists[i];
        while (temp) {
            inDegree[temp->vertex]++;
            temp = temp->next;
        }
    }

    // Enqueue nodes with 0 in-degree
    for (int i = 0; i < graph->numVertices; i++) {
        if (inDegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    printf("\nTopological Sort (Kahn's Algorithm): ");
    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        // Reduce in-degree of adjacent nodes
        Node* temp = graph->adjLists[current];
        while (temp) {
            inDegree[temp->vertex]--;
            if (inDegree[temp->vertex] == 0) {
                queue[rear++] = temp->vertex;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

int main() {
    int nodes = 6;
    Graph* graph = createGraph(nodes);

    addEdgeList(graph, 5, 2, 1);
    addEdgeList(graph, 5, 0, 1);
    addEdgeList(graph, 4, 0, 1);
    addEdgeList(graph, 4, 1, 1);
    addEdgeList(graph, 2, 3, 1);
    addEdgeList(graph, 3, 1, 1);

    printGraph(graph);

    BFS(graph, 5);
    DFS(graph, 5);

    topologicalSortDFS(graph);
    topologicalSortKahn(graph);

    return 0;
}
