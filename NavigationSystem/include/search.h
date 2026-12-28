#ifndef SEARCH_H
#define SEARCH_H

#include "graph.h"

/* Searching Algorithm requirement: linear + binary search */
int search_linearByName(Graph *g, const char *name);
int search_binaryById(Graph *g, int id);

#endif
