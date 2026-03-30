#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "graph.h"

// Create GraphNode
GraphNode* createGraphNode(int v, int w) {
    GraphNode* n = (GraphNode*)malloc(sizeof(GraphNode));
    n->vertex = v;
    n->weight = w;
    n->next = NULL;
    return n;
}

// Create graph
Graph* createGraph(int V) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->V = V;

    g->adjList = (GraphNode**)malloc(sizeof(GraphNode*) * V);

    for(int i = 0; i < V; i++)
        g->adjList[i] = NULL;

    return g;
}

// Add edge (undirected)
void addEdge(Graph* g, int u, int v, int weight) {
    GraphNode* n1 = createGraphNode(v, weight);
    n1->next = g->adjList[u];
    g->adjList[u] = n1;

    GraphNode* n2 = createGraphNode(u, weight);
    n2->next = g->adjList[v];
    g->adjList[v] = n2;
}

// BFS
void bfs(Graph* g, int start) {
    int* visited = (int*)calloc(g->V, sizeof(int));
    int* queue = (int*)malloc(sizeof(int) * g->V);

    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS: ");

    while(front < rear) {
        int u = queue[front++];
        printf("%d ", u);

        GraphNode* temp = g->adjList[u];

        while(temp) {
            int v = temp->vertex;

            if(!visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }

            temp = temp->next;
        }
    }

    free(queue);
    free(visited);
}

// DFS helper
void dfsUtil(Graph* g, int v, int* visited) {
    visited[v] = 1;
    printf("%d ", v);

    GraphNode* temp = g->adjList[v];

    while(temp) {
        if(!visited[temp->vertex])
            dfsUtil(g, temp->vertex, visited);

        temp = temp->next;
    }
}

// DFS
void dfs(Graph* g, int start) {
    int* visited = (int*)calloc(g->V, sizeof(int));

    printf("DFS: ");
    dfsUtil(g, start, visited);

    free(visited);
}

// Dijkstra
void dijkstra(Graph* g, int start) {
    int V = g->V;

    int* dist = (int*)malloc(sizeof(int) * V);
    int* visited = (int*)calloc(V, sizeof(int));

    for(int i = 0; i < V; i++)
        dist[i] = INT_MAX;

    dist[start] = 0;

    for(int i = 0; i < V - 1; i++) {
        int u = -1;

        for(int j = 0; j < V; j++) {
            if(!visited[j] && (u == -1 || dist[j] < dist[u]))
                u = j;
        }

        visited[u] = 1;

        GraphNode* temp = g->adjList[u];

        while(temp) {
            int v = temp->vertex;
            int w = temp->weight;

            if(dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }

            temp = temp->next;
        }
    }

    printf("Shortest distances from %d:\n", start);
    for(int i = 0; i < V; i++) {
        printf("To %d = %d\n", i, dist[i]);
    }

    free(dist);
    free(visited);
}

// Destroy graph
void destroyGraph(Graph* g) {
    for(int i = 0; i < g->V; i++) {
        GraphNode* curr = g->adjList[i];

        while(curr) {
            GraphNode* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }

    free(g->adjList);
    free(g);
}