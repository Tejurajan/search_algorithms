#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100

typedef struct {
    int to;
    int cost;
} Edge;

typedef struct {
    Edge edges[MAX_NODES];
    int edgeCount;
} Node;

Node graph[MAX_NODES];
int nodeCount;
int visited[MAX_NODES];
int bestCost = 1000000000;
int bestPath[MAX_NODES];
int bestPathLen = 0;

void addEdge(int from, int to, int cost) {
    graph[from].edges[graph[from].edgeCount].to = to;
    graph[from].edges[graph[from].edgeCount].cost = cost;
    graph[from].edgeCount++;
}

void bms(int current, int goal, int path[], int pathLen, int cost) {
    int i;
    if (current == goal) {
        if (cost < bestCost) {
            bestCost = cost;
            bestPathLen = pathLen;
            for (i = 0; i < pathLen; i++) {
                bestPath[i] = path[i];
            }
        }
        return;
    }

    visited[current] = 1;
    for (i = 0; i < graph[current].edgeCount; i++) {
        int next = graph[current].edges[i].to;
        int edgeCost = graph[current].edges[i].cost;
        if (!visited[next]) {
            path[pathLen] = next;
            bms(next, goal, path, pathLen + 1, cost + edgeCost);
        }
    }
    visited[current] = 0;
}

int main() {
    int startNode, goalNode;
    int path[MAX_NODES];
    int i;

    nodeCount = 5;
    for (i = 0; i < nodeCount; i++) {
        graph[i].edgeCount = 0;
    }

    addEdge(0, 1, 2);
    addEdge(0, 2, 4);
    addEdge(1, 2, 1);
    addEdge(1, 3, 7);
    addEdge(2, 4, 3);
    addEdge(3, 4, 1);

    startNode = 0;
    goalNode = 4;

    for (i = 0; i < nodeCount; i++) {
        visited[i] = 0;
    }

    path[0] = startNode;
    bms(startNode, goalNode, path, 1, 0);

    printf("Shortest path cost: %d\n", bestCost);
    printf("Path: ");
    for (i = 0; i < bestPathLen; i++) {
        printf("%d ", bestPath[i]);
    }
    printf("\n");

    return 0;
}

