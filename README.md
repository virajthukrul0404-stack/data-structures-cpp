# Data Structures in C++

Clean, self-contained C++ implementations of fundamental data structures with built-in test assertions and usage examples.

## Structure

| Topic | Implementation | Key Operations |
| --- | --- | --- |
| Arrays | [`01_arrays/dynamic_array.cpp`](01_arrays/dynamic_array.cpp) | `pushBack`, `popBack`, `insertAt`, `removeAt`, `get`, `set` |
| Linked List | [`02_linked_list/singly_linked_list.cpp`](02_linked_list/singly_linked_list.cpp) | `pushFront`, `pushBack`, `removeValue`, `search`, `reverse` |
| Stack | [`03_stack/stack.cpp`](03_stack/stack.cpp) | `push`, `pop`, `peek`, `isEmpty`, balanced parentheses check |
| Queue | [`04_queue/circular_queue.cpp`](04_queue/circular_queue.cpp) | `enqueue`, `dequeue`, `front`, `isFull`, `isEmpty` |
| Trees | [`05_trees/binary_search_tree.cpp`](05_trees/binary_search_tree.cpp) | `insert`, `search`, `inorder`, `preorder`, `postorder`, `height` |
| Hashing | [`06_hashing/hash_table.cpp`](06_hashing/hash_table.cpp) | `insert`, `find`, `remove`, separate chaining |
| Graphs | [`07_graphs/graph_bfs_dfs.cpp`](07_graphs/graph_bfs_dfs.cpp) | `addEdge`, `bfs`, `dfs` (adjacency list) |

## Compile & Run

Compile any file using `g++` (C++14 or newer):

```bash
g++ -std=c++14 -Wall -Wextra 01_arrays/dynamic_array.cpp -o dynamic_array
./dynamic_array
```

On Windows (MinGW):

```powershell
g++ -std=c++14 -Wall -Wextra 01_arrays/dynamic_array.cpp -o dynamic_array.exe
.\dynamic_array.exe
```
