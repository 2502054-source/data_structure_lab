// Task 10: Exploring a Computer Network (recursive DFS with a visited array)
#include <iostream>
#include <string>
using namespace std;

class Graph {
private:
    static const int N = 6;
    int adj[N][N];                 // adjacency matrix
    bool visited[N];               // visited array
    string name[N];

    void dfsRecursive(int u) {
        visited[u] = true;
        cout << name[u] << " ";
        for (int v = 0; v < N; v++)
            if (adj[u][v] == 1 && !visited[v])
                dfsRecursive(v);   // go as deep as possible first
    }

public:
    Graph() {
        for (int i = 0; i < N; i++) {
            name[i] = "PC" + to_string(i + 1);
            visited[i] = false;
            for (int j = 0; j < N; j++) adj[i][j] = 0;
        }
    }

    void addConnection(int a, int b) {
        adj[a - 1][b - 1] = 1;
        adj[b - 1][a - 1] = 1;
    }

    void dfs(int start) {
        for (int i = 0; i < N; i++) visited[i] = false;   // reset
        cout << "DFS traversal order starting from " << name[start - 1] << ":\n  ";
        dfsRecursive(start - 1);
        cout << "\n";
    }
};

int main() {
    Graph office;
    office.addConnection(1, 2);
    office.addConnection(1, 3);
    office.addConnection(2, 4);
    office.addConnection(3, 5);
    office.addConnection(4, 6);
    office.addConnection(5, 6);

    office.dfs(1);
    return 0;
}
