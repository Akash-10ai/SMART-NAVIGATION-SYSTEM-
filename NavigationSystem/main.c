#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/graph.h"
#include "include/stack.h"
#include "include/queue.h"
#include "include/dijkstra.h"
#include "include/sort.h"
#include "include/search.h"
#include "include/fileio.h"
#include "include/utils.h"

#define ADMIN_PASSWORD "admin123"

static int login(void) {
    char password[20];
    int attempts = 3;
    while (attempts > 0) {
        utils_readLine("Enter admin password to continue: ", password, sizeof(password));
        if (strcmp(password, ADMIN_PASSWORD) == 0) return 1;
        attempts--;
        printf("Incorrect password. %d attempt(s) remaining.\n", attempts);
    }
    return 0;
}

static void printMenu(void) {
    printf("\n================ NAVIGATION SYSTEM ================\n");
    printf(" 1. Add Location\n");
    printf(" 2. Update Location\n");
    printf(" 3. Delete Location\n");
    printf(" 4. Display All Locations\n");
    printf(" 5. Add Road Between Two Locations\n");
    printf(" 6. Search Location\n");
    printf(" 7. Sort & Display Locations\n");
    printf(" 8. Find Shortest Path (Dijkstra)\n");
    printf(" 9. Show Reachable Locations (BFS)\n");
    printf("10. Recursive DFS Traversal\n");
    printf("11. Undo Last Operation\n");
    printf("12. Reports / Summary\n");
    printf("13. Save Data To File\n");
    printf("14. Exit\n");
    printf("===========================================================\n");
}

int main(void) {
    if (!login()) {
        printf("Access denied.\n");
        return 1;
    }

    Graph g;
    Stack undoStack;

    graph_init(&g);
    stack_init(&undoStack);

    if (fileio_load(&g)) {
        printf("Saved navigation data loaded (%d location record(s)).\n", g.count);
    } else {
        printf("No saved data found - starting with an empty map.\n");
    }

    int choice;
    do {
        printMenu();
        choice = utils_readInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                char name[MAX_NAME_LEN];
                utils_readLine("Enter location name: ", name, sizeof(name));
                if (!graph_isValidName(name)) { printf("Name cannot be empty or contain '|'.\n"); break; }
                int id = graph_addLocation(&g, name);
                if (id == -1) { printf("Location limit reached.\n"); break; }
                OpRecord rec;
                strcpy(rec.action, "ADD_LOC");
                rec.id1 = id; rec.id2 = -1; rec.weight = -1;
                strncpy(rec.name, name, sizeof(rec.name) - 1);
                rec.name[sizeof(rec.name) - 1] = '\0';
                stack_push(&undoStack, rec);
                printf("Location \"%s\" added with ID %d.\n", name, id);
                break;
            }
            case 2: {
                int id = utils_readInt("Enter location ID to update: ");
                char name[MAX_NAME_LEN];
                utils_readLine("Enter new name: ", name, sizeof(name));
                if (!graph_isValidName(name))
                    printf("Name cannot be empty or contain '|'.\n");
                else if (graph_updateLocation(&g, id, name))
                    printf("Location updated.\n");
                else
                    printf("Location ID %d not found.\n", id);
                break;
            }
            case 3: {
                int id = utils_readInt("Enter location ID to delete: ");
                if (graph_deleteLocation(&g, id))
                    printf("Location deleted. (Note: deletions cannot be undone.)\n");
                else
                    printf("Location ID %d not found.\n", id);
                break;
            }
            case 4:
                graph_displayAll(&g);
                break;
            case 5: {
                int src = utils_readInt("Enter source location ID: ");
                int dest = utils_readInt("Enter destination location ID: ");
                int weight = utils_readInt("Enter road distance (km): ");
                if (weight <= 0 || weight > MAX_DISTANCE) {
                    printf("Distance must be between 1 and %d km.\n", MAX_DISTANCE);
                    break;
                }
                if (graph_addRoad(&g, src, dest, weight)) {
                    OpRecord rec;
                    strcpy(rec.action, "ADD_ROAD");
                    rec.id1 = src; rec.id2 = dest; rec.weight = weight;
                    rec.name[0] = '\0';
                    stack_push(&undoStack, rec);
                    printf("Road added between %d and %d (%d km).\n", src, dest, weight);
                } else {
                    printf("Invalid location ID(s).\n");
                }
                break;
            }
            case 6: {
                int sub = utils_readInt("Search by  1) Name (linear)  2) ID (binary): ");
                if (sub == 1) {
                    char name[MAX_NAME_LEN];
                    utils_readLine("Enter location name: ", name, sizeof(name));
                    search_linearByName(&g, name);
                } else if (sub == 2) {
                    int id = utils_readInt("Enter location ID: ");
                    search_binaryById(&g, id);
                } else {
                    printf("Invalid option.\n");
                }
                break;
            }
            case 7: {
                int sub = utils_readInt("Sort by  1) Name  2) ID: ");
                if (sub == 1) sort_displayByName(&g);
                else if (sub == 2) sort_displayById(&g);
                else printf("Invalid option.\n");
                break;
            }
            case 8: {
                int src = utils_readInt("Enter source location ID: ");
                int dest = utils_readInt("Enter destination location ID: ");
                dijkstra_shortestPath(&g, src, dest);
                break;
            }
            case 9: {
                int src = utils_readInt("Enter source location ID: ");
                graph_bfsReachable(&g, src);
                break;
            }
            case 10: {
                int src = utils_readInt("Enter source location ID: ");
                int idx = graph_findIndexById(&g, src);
                if (idx == -1) { printf("Invalid location ID.\n"); break; }
                int visited[MAX_LOCATIONS] = {0};
                printf("\nDFS traversal from %s:\n", g.locations[idx].name);
                graph_dfsReachable(&g, idx, visited);
                break;
            }
            case 11: {
                OpRecord rec;
                if (!stack_pop(&undoStack, &rec)) {
                    printf("Nothing to undo.\n");
                    break;
                }
                /* a later delete may already have removed what this record added */
                if (graph_findIndexById(&g, rec.id1) == -1 ||
                    (rec.id2 != -1 && graph_findIndexById(&g, rec.id2) == -1)) {
                    printf("Nothing to undo: that location has since been deleted.\n");
                    break;
                }
                if (strcmp(rec.action, "ADD_LOC") == 0) {
                    graph_deleteLocation(&g, rec.id1);
                    printf("Undo: removed location \"%s\" (ID %d).\n", rec.name, rec.id1);
                } else if (strcmp(rec.action, "ADD_ROAD") == 0) {
                    graph_removeRoad(&g, rec.id1, rec.id2);
                    printf("Undo: removed road between %d and %d.\n", rec.id1, rec.id2);
                }
                break;
            }
            case 12: {
                int activeCount = 0;
                for (int i = 0; i < g.count; i++) if (g.locations[i].active) activeCount++;
                printf("\n---------------- REPORT ----------------\n");
                printf("Total active locations : %d\n", activeCount);
                printf("Total roads             : %d\n", graph_totalRoads(&g));
                printf("Pending undo operations : %d\n", undoStack.size);
                printf("------------------------------------------\n");
                break;
            }
            case 13:
                if (fileio_save(&g)) printf("Data saved successfully.\n");
                else printf("Failed to save data.\n");
                break;
            case 14:
                if (fileio_save(&g)) printf("Data saved. Goodbye!\n");
                else printf("Warning: data was NOT saved.\n");
                break;
            default:
                printf("Invalid choice. Please select 1-14.\n");
        }
    } while (choice != 14);

    graph_freeAdjList(&g);
    stack_freeAll(&undoStack);
    return 0;
}
