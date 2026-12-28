# Smart Navigation System

A console-based Navigation System built in C for the **Final Capstone Project —
Industry-Oriented Data Structures & Algorithms Using C**. It models a city's
locations and roads as a **weighted graph** and uses **Dijkstra's Algorithm**
to find the shortest route between any two places, per the project's domain
requirements.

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
| File Storage        | 13, auto on exit | persists to `sample-data/navigation_data.txt` |
| Error Handling      | throughout      | input validation on every prompt (no crashes on bad input) |
| Exit Module         | 14             | saves data before terminating |

## Data Structures & Algorithms used (10 of 10 mandatory concepts)

- **Structures** — `Location`, `AdjNode`, `Graph`, `Stack`/`OpRecord`, `Queue`
- **Functions** — modular design across 8 `.c`/`.h` module pairs
- **Dynamic Memory Allocation** — `malloc`/`free` for every adjacency, stack, and queue node
- **File Handling** — save/load locations + roads to a text file
- **Searching Algorithm** — linear search (by name) and binary search (by ID)
- **Sorting Algorithm** — recursive quicksort (by name and by ID)
- **Linked List / Stack / Queue** — adjacency list, undo stack, BFS queue
- **Graph** — adjacency-list graph with Dijkstra's shortest path
- **Recursion** — quicksort, recursive DFS, recursive path printing
- **Complexity Analysis** — see [`docs/complexity_analysis.md`](docs/complexity_analysis.md)

## Project Structure

```
NavigationSystem/
├── src/            # module implementations (.c)
├── include/         # module headers (.h)
├── docs/            # complexity analysis
├── report/          # project report (add your PDF here)
├── presentation/    # slides (add your PPT/PDF here)
├── screenshots/     # output screenshots (add PNG/JPG here)
├── sample-data/      # persisted navigation_data.txt lives here after first save
├── README.md
├── LICENSE
├── Makefile
└── main.c
```

## Build & Run

Requires `gcc` and `make`.

```bash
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

- **Undirected roads**: every road is stored on both endpoints' adjacency
  lists, so `graph_totalRoads()` divides the raw count by 2.
- **Soft delete**: deleting a location sets an `active` flag instead of
  shifting the array, keeping every other location's array index (and
  therefore its adjacency-list slot) stable.
- **Undo scope**: only *Add Location* and *Add Road* are pushed to the undo
  stack — they're cleanly reversible. Delete is destructive by nature and is
  called out as such in the UI.
- **Dijkstra**: O(n²) array-based implementation, chosen for simplicity at
  the graph sizes this app targets. See `docs/complexity_analysis.md` for the
  trade-off discussion.

## DSA Concept → Requirement Mapping

This project fulfills the "Navigation System" domain (`Graph, Dijkstra
Algorithm`) from the capstone's suggested project list, and implements all
ten items in the "Minimum Technical Requirements" checklist rather than only
the required minimum of eight.

## Future Enhancements

- Priority-queue (binary heap) Dijkstra for O((V+E) log V) performance
- Hash table for O(1) average-case ID lookups instead of linear scan
- Multi-hop undo history (currently only the most recent reversible action)
- A* search using coordinate-based heuristics for faster pathfinding
