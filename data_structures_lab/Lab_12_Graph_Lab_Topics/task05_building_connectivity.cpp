// Task 5: University Building Connectivity (is the graph connected?)
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
private:
    vector<string> names;
    vector<vector<int>> adj;

    int indexOf(const string& name) {
        for (int i = 0; i < (int)names.size(); i++)
            if (names[i] == name) return i;
        return -1;
    }

    void dfs(int u, vector<bool>& visited) {
        visited[u] = true;
        for (int v : adj[u])
            if (!visited[v]) dfs(v, visited);
    }

public:
    void addBuilding(const string& n) { names.push_back(n); adj.push_back(vector<int>()); }

    void addWalkway(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        if (i == -1 || j == -1) return;
        adj[i].push_back(j);
        adj[j].push_back(i);
    }

    bool isConnected() {
        vector<bool> visited(names.size(), false);
        dfs(0, visited);                       // start from the first building
        for (bool v : visited)
            if (!v) return false;              // some building was not reached
        return true;
    }

    void showResult(const string& title) {
        cout << title << "\n";
        cout << "  Result: The graph is " << (isConnected() ? "CONNECTED" : "DISCONNECTED") << "\n\n";
    }
};

Graph buildCampus(bool includeAllWalkways) {
    Graph g;
    g.addBuilding("Library");
    g.addBuilding("Admin Block");
    g.addBuilding("Cafeteria");
    g.addBuilding("CS Lab");
    g.addBuilding("Auditorium");

    g.addWalkway("Library", "Admin Block");
    g.addWalkway("Admin Block", "Cafeteria");
    g.addWalkway("Cafeteria", "CS Lab");
    if (includeAllWalkways)
        g.addWalkway("CS Lab", "Auditorium");  // without this, Auditorium is cut off
    return g;
}

int main() {
    Graph complete = buildCampus(true);
    complete.showResult("Campus 1: all walkways built");

    Graph broken = buildCampus(false);
    broken.showResult("Campus 2: Auditorium walkway missing");
    return 0;
}
