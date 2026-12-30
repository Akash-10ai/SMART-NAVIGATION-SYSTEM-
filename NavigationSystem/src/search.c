#include <stdio.h>
#include <string.h>
#include "../include/search.h"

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

/* Binary Search - O(log n). The locations array is already ordered by ID
   (IDs are assigned sequentially), so no sorting is needed. */
int search_binaryById(Graph *g, int id) {
    int low = 0, high = g->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (g->locations[mid].id == id) {
            if (!g->locations[mid].active) break;  /* soft-deleted */
            printf("\nFound -> ID: %d, Name: %s (binary search)\n", id, g->locations[mid].name);
            return id;
        } else if (g->locations[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    printf("\nLocation with ID %d not found.\n", id);
    return -1;
}
