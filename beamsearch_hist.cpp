#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100
#define BEAM_WIDTH 2  

typedef struct {
    int node;
    int cost;
} State;

int graph[MAX_NODES][MAX_NODES];
int heuristic[MAX_NODES];
bool visited[MAX_NODES];
int num_nodes;


int compare(const void *a, const void *b) {
    State *s1 = (State *)a;
    State *s2 = (State *)b;
    return s1->cost - s2->cost;
}

void beamSearchWithHistory(int start, int goal) {
    State frontier[MAX_NODES];
    int frontier_size = 0;

    frontier[frontier_size++] = (State){start, heuristic[start]};
    visited[start] = true;

    while (frontier_size > 0) {
      
        for (int i = 0; i < frontier_size; i++) {
            if (frontier[i].node == goal) {
                printf("Goal %d found!\n", goal);
                return;
            }
        }

       
        State next_level[MAX_NODES];
        int next_size = 0;

       
        for (int i = 0; i < frontier_size; i++) {
            int current = frontier[i].node;
            for (int j = 0; j < num_nodes; j++) {
                if (graph[current][j] && !visited[j]) {
                    visited[j] = true;
                    next_level[next_size++] = (State){j, heuristic[j]};
                }
            }
        }

       
        qsort(next_level, next_size, sizeof(State), compare);

       
        frontier_size = 0;
        for (int i = 0; i < next_size && i < BEAM_WIDTH; i++) {
            frontier[frontier_size++] = next_level[i];
        }
    }

    printf("Goal not found.\n");
}

int main() {
   
    num_nodes = 6;
    int temp_graph[6][6] = {
        {0, 1, 1, 0, 0, 0},
        {0, 0, 0, 1, 1, 0},
        {0, 0, 0, 0, 1, 1},
        {0, 0, 0, 0, 0, 1},
        {0, 0, 0, 0, 0, 1},
        {0, 0, 0, 0, 0, 0}
    };

    
    for (int i = 0; i < num_nodes; i++)
        for (int j = 0; j < num_nodes; j++)
            graph[i][j] = temp_graph[i][j];

    
    int temp_heuristic[6] = {5, 3, 4, 2, 1, 0};
    for (int i = 0; i < num_nodes; i++)
        heuristic[i] = temp_heuristic[i];

   
    for (int i = 0; i < num_nodes; i++)
        visited[i] = false;

    int start = 0, goal = 5;
    beamSearchWithHistory(start, goal);

    return 0;
}

