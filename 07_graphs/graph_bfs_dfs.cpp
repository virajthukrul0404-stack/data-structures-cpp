#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

/**
 * Graph: Unweighted graph using adjacency lists with BFS and DFS traversals.
 */
class Graph {
private:
    int vertices_;
    std::vector<std::vector<int>> adj_;

    void dfsHelper(int node, std::vector<bool>& visited, std::vector<int>& order) const {
        visited[node] = true;
        order.push_back(node);
        for (int neighbor : adj_[node]) {
            if (!visited[neighbor]) {
                dfsHelper(neighbor, visited, order);
            }
        }
    }

public:
    explicit Graph(int vertices) : vertices_(vertices), adj_(vertices) {}

    void addEdge(int u, int v, bool undirected = true) {
        adj_[u].push_back(v);
        if (undirected) {
            adj_[v].push_back(u);
        }
    }

    std::vector<int> bfs(int start) const {
        std::vector<bool> visited(vertices_, false);
        std::vector<int> order;
        std::queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);

            for (int neighbor : adj_[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        return order;
    }

    std::vector<int> dfs(int start) const {
        std::vector<bool> visited(vertices_, false);
        std::vector<int> order;
        dfsHelper(start, visited, order);
        return order;
    }
};

int main() {
    Graph g(5);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);

    std::vector<int> bfsOrder = g.bfs(0);
    std::vector<int> expectedBfs = {0, 1, 2, 3, 4};
    assert(bfsOrder == expectedBfs);

    std::vector<int> dfsOrder = g.dfs(0);
    std::vector<int> expectedDfs = {0, 1, 3, 2, 4};
    assert(dfsOrder == expectedDfs);

    std::cout << "Graph BFS & DFS tests passed.\n";
    return 0;
}
