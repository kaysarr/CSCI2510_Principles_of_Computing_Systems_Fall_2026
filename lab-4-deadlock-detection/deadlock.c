#include <stdio.h>

#define NUM_PROCS 15
#define NUM_RES 15

int wait_edge[NUM_PROCS][NUM_RES];
int held_by[NUM_RES];

void init() {
    for (int p = 0; p < NUM_PROCS; p++)
        for (int r = 0; r < NUM_RES; r++)
            wait_edge[p][r] = 0;
    for (int r = 0; r < NUM_RES; r++)
        held_by[r] = -1;
}

int search_process(int visited[], int start, int process);

int search_resource(int visited[], int start, int resource) {
    int holder = held_by[resource];
    if (holder == -1)
        return 0;
    if (holder == start) {
        printf("RESOURCE %d -> PROCESS %d\n", resource, holder);
        return 1;
    }
    if (visited[holder])
        return 0;
    visited[holder] = 1;
    if (search_process(visited, start, holder)) {
        printf("RESOURCE %d -> PROCESS %d\n", resource, holder);
        return 1;
    }
    return 0;
}

int search_process(int visited[], int start, int process) {
    for (int r = 0; r < NUM_RES; r++) {
        if (wait_edge[process][r]) {
            if (search_resource(visited, start, r)) {
                printf("PROCESS %d -> RESOURCE %d\n", process, r);
                return 1;
            }
        }
    }
    return 0;
}

int start_search(int start) {
    int visited[NUM_PROCS];
    for (int i = 0; i < NUM_PROCS; i++) visited[i] = 0;
    visited[start] = 1;
    return search_process(visited, start, start);
}

int acquire(int p, int r) {
    if (held_by[r] == -1)
        held_by[r] = p;
    else
        wait_edge[p][r] = 1;
    return start_search(p);
}

int release(int p, int r) {
    if (held_by[r] != p)
        return 0;
    held_by[r] = -1;
    for (int q = 0; q < NUM_PROCS; q++) {
        if (wait_edge[q][r]) {
            wait_edge[q][r] = 0;
            held_by[r] = q;
            return start_search(q);
        }
    }
    return 0;
}

int main() {
    init();
    int p, r;
    char action;
    while (scanf("%d %c %d", &p, &action, &r) == 3) {
        int deadlock = 0;
        if (action == 'a')
            deadlock = acquire(p, r);
        else if (action == 'r')
            deadlock = release(p, r);
        if (deadlock)
            return -1;
    }
    return 0;
}