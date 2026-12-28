#ifndef FILEIO_H
#define FILEIO_H

#include "graph.h"

#define DATA_FILE "sample-data/navigation_data.txt"

/* File Handling requirement: persistent storage across runs */
int fileio_save(Graph *g);
int fileio_load(Graph *g);

#endif
