#include <stdio.h>
#include <string.h>
#include "../include/search.h"
#include "../include/sort.h"

/* Linear Search - O(n) */
int search_linearByName(Graph *g, const char *name) {
    for (int i = 0; i < g->count; i++) {
        if (g->locations[i].active && strcmp(g->locations[i].name, name) == 0) {
            printf("\nFound -> ID: %d, Name: %s\n", g->locations[i].id, g->locations[i].name);
            return g->locations[i].id;
        }
    }
    printf("\nLocation \"%s\" not found.\n", name);
    return -1;
}

/* Binary Search - O(log n) - runs on a sorted copy of active locations */
int search_binaryById(Graph *g, int id) {
    Location temp[MAX_LOCATIONS];
    int n = 0;
    for (int i = 0; i < g->count; i++)
        if (g->locations[i].active) temp[n++] = g->locations[i];

    if (n == 0) { printf("\nNo locations to search.\n"); return -1; }
    if (n > 1) quicksortById(temp, 0, n - 1);

    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (temp[mid].id == id) {
            printf("\nFound -> ID: %d, Name: %s (binary search)\n", temp[mid].id, temp[mid].name);
            return id;
        } else if (temp[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    printf("\nLocation with ID %d not found.\n", id);
    return -1;
}
