#ifndef GRAPH_H
#define GRAPH_H

typedef struct GraphNode {
    int vertex;
    int weight;
    struct GraphNode* next;
} GraphNode;

typedef struct {
    int V;
    GraphNode** adjList;
} Graph;

// Core
Graph* createGraph(int V);
void addEdge(Graph* g, int u, int v, int weight);

// Traversals
void bfs(Graph* g, int start);
void dfs(Graph* g, int start);

// Algorithms
void dijkstra(Graph* g, int start);

// Cleanup
void destroyGraph(Graph* g);

#endif