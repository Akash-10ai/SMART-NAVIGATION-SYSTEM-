# Smart Navigation System

A console application in C that models a city's locations and roads as a **weighted graph** and uses **Dijkstra's algorithm** to find the shortest route between two places.

## Features / Modules

| Module              | Menu Option(s) | Description |
|-----------------  --|----------------|-------------|
| Authentication/Menu | login screen + menu | simple admin-password gate, then a numbered menu loop |
| CRUD Operations     | 1–4            | Add, Update, Delete (soft delete), Display all locations |
| Road Management     | 5              | connect two locations with a weighted (distance) road |
| Searching           | 6              | linear search by name, binary search by ID |
| Sorting             | 7              | recursive quicksort, display by name or by ID |
| Shortest Path       | 8              | Dijkstra's Algorithm, prints distance + route |
| Graph Traversal     | 9, 10          | BFS (queue) and recursive DFS reachability |
| Undo                | 11             | stack-based undo for Add Location / Add Road |
| Reports             | 12             | location count, road count, pending undo count |
| File Storage        | 13, auto on exit | persists to `NavigationSystem/sample-data/navigation_data.txt` |
| Error Handling      | throughout      | validates numbers, names and distances |
| Exit Module         | 14             | saves data before terminating |

## Data Structures and Algorithms

- **Graph** as adjacency lists, with Dijkstra's shortest path
- **Queue** for BFS, **recursion** for DFS and path printing
- **Stack** for multi-step undo
- **Quicksort** and **linear / binary search**
- **Dynamic memory** and **file persistence**
- Time and space costs: [complexity analysis](NavigationSystem/docs/complexity_analysis.md)

## Project Structure

```
NavigationSystem/
├── src/           # module implementations (.c)
├── include/       # module headers (.h)
├── docs/          # complexity analysis
├── sample-data/   # saved data is written here
├── LICENSE
├── Makefile
└── main.c
```

## Build & Run

Requires `gcc` and `make`.

```bash
cd NavigationSystem
make            # builds ./navigation_system
./navigation_system
make clean      # removes build artifacts
```

Default admin password: `admin123` (change `ADMIN_PASSWORD` in `main.c`).

## Sample Session

```
1. Add Location        -> "City Center", "Airport", "Mall", "Station"
5. Add Road             -> connect them with distances (km)
8. Find Shortest Path   -> enter source & destination IDs
```

## Design Notes

- **Undirected roads** are stored on both endpoints' adjacency lists.
- **Soft delete** keeps array positions stable, so a location's ID maps
  directly to its index. Its roads are removed from both ends.
- **Undo** covers *Add Location* and *Add Road*, over any number of steps
  in the current session. Deletion cannot be undone.
- **Limits:** 100 locations (including deleted ones), 100000 km per road.

## Future Enhancements

- Binary-heap Dijkstra for O((V+E) log V) performance
- A* search using location coordinates
- Undo for deletion
