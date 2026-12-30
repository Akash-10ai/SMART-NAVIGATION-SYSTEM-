#include <stdio.h>
#include <string.h>
#include "../include/sort.h"

static void swap(Location *a, Location *b) {
    Location temp = *a;
    *a = *b;
    *b = temp;
}

static int partitionByName(Location arr[], int low, int high) {
    /* middle element as pivot: sorted input no longer hits the O(n^2) case */
    swap(&arr[low + (high - low) / 2], &arr[high]);
    char *pivot = arr[high].name;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (strcmp(arr[j].name, pivot) < 0) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

/* Recursive quicksort by name */
void quicksortByName(Location arr[], int low, int high) {
    if (low < high) {
        int p = partitionByName(arr, low, high);
        quicksortByName(arr, low, p - 1);
        quicksortByName(arr, p + 1, high);
    }
}

static int partitionById(Location arr[], int low, int high) {
    swap(&arr[low + (high - low) / 2], &arr[high]);
    int pivot = arr[high].id;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].id < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

/* Recursive quicksort by id */
void quicksortById(Location arr[], int low, int high) {
    if (low < high) {
        int p = partitionById(arr, low, high);
        quicksortById(arr, low, p - 1);
        quicksortById(arr, p + 1, high);
    }
}

void sort_displayByName(Graph *g) {
    Location temp[MAX_LOCATIONS];
    int n = 0;
    for (int i = 0; i < g->count; i++)
        if (g->locations[i].active) temp[n++] = g->locations[i];

    if (n > 1) quicksortByName(temp, 0, n - 1);

    printf("\n%-6s %-25s\n", "ID", "Location Name (sorted A-Z)");
    printf("--------------------------------\n");
    for (int i = 0; i < n; i++)
        printf("%-6d %-25s\n", temp[i].id, temp[i].name);
    if (n == 0) printf("(no locations yet)\n");
}

void sort_displayById(Graph *g) {
    Location temp[MAX_LOCATIONS];
    int n = 0;
    for (int i = 0; i < g->count; i++)
        if (g->locations[i].active) temp[n++] = g->locations[i];

    if (n > 1) quicksortById(temp, 0, n - 1);

    printf("\n%-6s %-25s\n", "ID", "Location Name (sorted by ID)");
    printf("--------------------------------\n");
    for (int i = 0; i < n; i++)
        printf("%-6d %-25s\n", temp[i].id, temp[i].name);
    if (n == 0) printf("(no locations yet)\n");
}
