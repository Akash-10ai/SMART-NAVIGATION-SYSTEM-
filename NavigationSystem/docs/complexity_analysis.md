# Complexity Analysis

Time and space complexity for every major operation in the Navigation System.
`n` = number of location records, `m` = number of roads (edges).

| Module            | Operation                     | Time Complexity        | Space Complexity | Notes |
|--------------------|--------------------------------|--------------------------|--------------------|-------|
| Location CRUD      | Add Location                   | O(1)                     | O(1)               | appended to array |
| Location CRUD      | Update Location                | O(1) | O(1) | ID maps directly to array index |
| Location CRUD      | Delete Location (soft delete)  | O(m) worst | O(1) | removes the node's roads from each neighbour's list |
| Location CRUD      | Display All                    | O(n + m)                 | O(1)               | walks every location + its roads |
| Graph              | Add Road                       | O(1) | O(1) | two malloc'd adjacency nodes |
| Graph              | Remove Road                    | O(deg(v))                | O(1)               | linked-list unlink |
| Searching          | Linear Search by Name          | O(n)                     | O(1)               | worst case scans all locations |
| Searching          | Binary Search by ID            | O(log n) | O(1) | array is already ordered by ID |
| Sorting            | Quicksort (by name / by id)    | O(n log n) average, O(n²) worst | O(n) array copy + recursion stack | Lomuto partition, middle-element pivot |
| Graph Traversal    | BFS (reachability)             | O(n + m)                 | O(n)               | queue-based |
| Graph Traversal    | DFS (recursive traversal)      | O(n + m)                 | O(n) (call stack)  | recursion depth up to n |
| Shortest Path      | Dijkstra's Algorithm           | O(n² + m) | O(n) | array-based min extraction (no priority queue); a binary heap would give O((n+m) log n) |
| Undo                | Push / Pop                    | O(1)                     | O(1)               | singly linked stack |
| File I/O            | Save                           | O(n + m)                 | O(1)               | streams every record once |
| File I/O            | Load                           | O(n + m)                 | O(1)               | streams every record once |

## Why an O(n²) Dijkstra instead of a heap-based O((n+m) log n) one?

The console app targets small-to-moderate maps (`MAX_LOCATIONS = 100`), where the
constant-factor simplicity of an array scan outperforms the overhead of maintaining
a binary heap in C. This trade-off is called out explicitly here and in the code
comments (`src/dijkstra.c`) for the maps this application handles.

## Space complexity of the graph itself

The graph uses an adjacency list, so total space is O(n + m) rather than the
O(n²) an adjacency matrix would need — appropriate since real road networks are
sparse (each location connects to only a few neighbors, not all of them).
