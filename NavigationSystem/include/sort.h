#ifndef SORT_H
#define SORT_H

#include "graph.h"

/* Sorting Algorithm + Recursion requirement: recursive quicksort */
void quicksortByName(Location arr[], int low, int high);
void quicksortById(Location arr[], int low, int high);

void sort_displayByName(Graph *g);
void sort_displayById(Graph *g);

#endif
