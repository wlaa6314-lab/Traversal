# DFS and BFS Traversal from Any Start Vertex

A Python program that reads an undirected graph from a text file, converts it to an adjacency list, and runs three traversals from any start vertex:

- **DFS (recursive)**
- **DFS (iterative, using a stack)**
- **BFS (using a queue)**

It also prints the visited order for each traversal and the **number of connected components** (computed with BFS).

## Files

| File | Description |
|------|-------------|
| `graph_traversal.py` | The full implementation |
| `graph.txt` | Sample input graph |
| `README.md` | This file |

## Input Format

```
6 7
0 1
0 2
1 3
1 4
2 4
3 5
4 5
```

- First line: `n m` — number of vertices and number of edges.
- Next `m` lines: `u v` — an undirected edge between vertices `u` and `v`.
- Vertices are numbered `0` to `n-1`.

## How to Run

```bash
python graph_traversal.py [graph_file] [start_vertex]
```

Both arguments are optional (defaults: `graph.txt` and start vertex `0`).

```bash
python graph_traversal.py                 # graph.txt, start at 0
python graph_traversal.py graph.txt 3     # start at vertex 3
```

Requires Python 3 only (no external libraries).

## Sample Output

```
Adjacency list:
  0: [1, 2]
  1: [0, 3, 4]
  2: [0, 4]
  3: [1, 5]
  4: [1, 2, 5]
  5: [3, 4]

Start vertex: 0
DFS (recursive): 0 1 3 5 4 2
DFS (stack):     0 1 3 5 4 2
BFS (queue):     0 1 2 3 4 5

Number of connected components: 1
```

## How It Works

1. **`read_graph`** reads `n` and `m`, then builds the adjacency list. Each edge `u v` is added in both directions. Neighbor lists are sorted so the visiting order is deterministic.
2. **`dfs_recursive`** marks a vertex visited, records it, and recursively visits each unvisited neighbor.
3. **`dfs_stack`** uses an explicit stack. Neighbors are pushed in reverse order so the smallest neighbor is popped first, which gives the same order as the recursive version.
4. **`bfs_queue`** uses `collections.deque`. A vertex is marked visited when it is enqueued, so it is never added twice.
5. **`count_components`** (extension) loops over all vertices; each time it finds an unvisited vertex, it runs BFS from it (marking the whole component) and increments the counter.

## Complexity

- Time: `O(V + E)` for each traversal and for counting components.
- Space: `O(V + E)` for the adjacency list, plus `O(V)` for the visited array and stack/queue/recursion depth.

## Notes

- The traversals print only the vertices reachable from the chosen start vertex. If the graph is disconnected, the component count shows how many separate pieces exist.
- The recursive DFS can hit Python's recursion limit on very deep graphs (about 1000 levels); the stack version does not have this limitation.
