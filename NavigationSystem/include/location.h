#ifndef LOCATION_H
#define LOCATION_H

#define MAX_NAME_LEN 50

/* Structures requirement: core record stored for every place on the map */
typedef struct {
    int  id;
    char name[MAX_NAME_LEN];
    int  active;   /* 1 = active, 0 = soft-deleted (kept so IDs never get reused) */
} Location;

#endif
