#include <stdio.h>

#define MAX_NODES 6


int oracle_next_step(int current, int goal, int oracle_path[], int path_len) {
    for (int i = 0; i < path_len - 1; i++) {
        if (oracle_path[i] == current) {
            return oracle_path[i + 1]; 
        }
    }
    return -1;
}

void oracle_search(int start, int goal, int oracle_path[], int path_len) {
    int current = start;
    printf("Oracle Search Path: ");
    while (current != goal) {
        printf("%d -> ", current);
        current = oracle_next_step(current, goal, oracle_path, path_len);
        if (current == -1) {
            printf("No path found by oracle.\n");
            return;
        }
    }
    printf("%d\n", goal);
}

int main() {
    int start = 0;
    int goal = 5;

    
    int oracle_path[] = {0, 1, 3, 5};
    int path_len = sizeof(oracle_path) / sizeof(oracle_path[0]);

    oracle_search(start, goal, oracle_path, path_len);

    return 0;
}

