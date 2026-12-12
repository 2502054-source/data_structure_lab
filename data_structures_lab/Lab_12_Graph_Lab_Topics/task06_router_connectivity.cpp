// Task 6: Internet Network Connectivity (are all routers reachable?)
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
private:
    int n;
    vector<vector<int>> adj;

    void dfs(int u, vector<bool>& visited) {
        visited[u] = true;
        for (int v : adj[u])
            if (!visited[v]) dfs(v, visited);
    }

public:
    Graph(int routers) : n(routers), adj(routers) {}

    void addLink(int a, int b) {               // routers numbered 1..n
        adj[a - 1].push_back(b - 1);
        adj[b - 1].push_back(a - 1);
    }

    void checkReachability(const string& title) {
        vector<bool> visited(n, false);
        dfs(0, visited);                       // everything reachable from Router 1

        cout << title << "\n";
        bool all = true;
        for (int i = 0; i < n; i++) {
            cout << "  Router " << i + 1 << ": " << (visited[i] ? "reachable" : "NOT reachable") << "\n";
            if (!visited[i]) all = false;
        }
        cout << "  => " << (all ? "All routers can communicate with each other."
                                : "Some routers cannot communicate with the rest.") << "\n\n";
    }
};

int main() {
    Graph network1(6);
    network1.addLink(1, 2);
    network1.addLink(2, 3);
    network1.addLink(3, 4);
    network1.addLink(4, 5);
    network1.addLink(5, 6);
    network1.addLink(2, 5);
    network1.checkReachability("Network 1: all links working");

    Graph network2(6);
    network2.addLink(1, 2);
    network2.addLink(2, 3);
    network2.addLink(3, 4);
    network2.addLink(5, 6);                    // links 4-5 missing -> network splits
    network2.checkReachability("Network 2: link between Router 4 and Router 5 failed");
    return 0;
}
