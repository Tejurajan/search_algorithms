#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 100


typedef struct {
    int nodes[MAX][MAX];
    int size;
} Graph;


bool visited[MAX];


void addEdge(Graph* g, int u, int v) {
    g->nodes[u][v] = 1;
    g->nodes[v][u] = 1;
}


void dfs_history(Graph* g, int start) {
    printf("%d ", start);
    visited[start] = true;

    for (int i = 0; i < g->size; i++) {
        if (g->nodes[start][i] && !visited[i]) {
            dfs_history(g, i);
        }
    }
}

int main() {
    Graph g;
    g.size = 6; 
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            g.nodes[i][j] = 0;
        }
        visited[i] = false;
    }

   
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 1, 4);
    addEdge(&g, 2, 5);

    printf("DFS with History (avoiding revisits):\n");
    dfs_history(&g, 0);

    return 0;
}

