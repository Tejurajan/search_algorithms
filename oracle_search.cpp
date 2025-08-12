#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100


int graph[MAX][MAX];
int visited[MAX];
int oraclePath[MAX];
int pathLength;
int n; 


void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1; 
}


void oracleSearchWithHistory(int start, int goal) {
    printf("Oracle-guided path from %d to %d:\n", start, goal);

    for (int i = 0; i < pathLength; i++) {
        int node = oraclePath[i];

        if (!visited[node]) {
            visited[node] = 1;
            printf("%d ", node);
        }

        if (node == goal) {
            printf("\nGoal reached!\n");
            return;
        }
    }

    printf("\nGoal not found in oracle path.\n");
}

int main() {
    
    n = 6;
    memset(graph, 0, sizeof(graph));
    memset(visited, 0, sizeof(visited));

    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(2, 3);
    addEdge(3, 4);
    addEdge(4, 5);

    
    int tempPath[] = {0, 1, 2, 3, 4, 5};
    pathLength = sizeof(tempPath) / sizeof(tempPath[0]);
    memcpy(oraclePath, tempPath, sizeof(tempPath));

    int start = 0, goal = 5;

    oracleSearchWithHistory(start, goal);

    return 0;
}

