// Task 9: Exploring a University Campus (DFS using adjacency list and a stack)
#include <iostream>
#include <vector>
#include <stack>
#include <string>
using namespace std;

class Graph {
private:
    vector<string> buildings;
    vector<vector<int>> adj;

    int indexOf(const string& name) {
        for (int i = 0; i < (int)buildings.size(); i++)
            if (buildings[i] == name) return i;
        return -1;
    }

public:
    void addBuilding(const string& n) { buildings.push_back(n); adj.push_back(vector<int>()); }

    void addConnection(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        adj[i].push_back(j);
        adj[j].push_back(i);
    }

    void displayAdjacencyList() {
        cout << "Adjacency List:\n";
        for (int i = 0; i < (int)buildings.size(); i++) {
            cout << "  " << buildings[i] << " -> ";
            for (int k = 0; k < (int)adj[i].size(); k++) {
                cout << buildings[adj[i][k]];
                if (k + 1 < (int)adj[i].size()) cout << ", ";
            }
            cout << "\n";
        }
    }

    void dfs(const string& startName) {
        int start = indexOf(startName);
        if (start == -1) { cout << "Start building not found!\n"; return; }

        vector<bool> visited(buildings.size(), false);
        stack<int> st;
        st.push(start);

        cout << "\nDFS starting from " << startName << ":\n  ";
        bool first = true;
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            if (visited[u]) continue;
            visited[u] = true;
            if (!first) cout << " -> ";
            cout << buildings[u];
            first = false;
            // push neighbours in reverse so the first neighbour is explored first
            for (int k = (int)adj[u].size() - 1; k >= 0; k--)
                if (!visited[adj[u][k]]) st.push(adj[u][k]);
        }
        cout << "\n";
    }
};

int main() {
    Graph campus;
    string names[7] = {"Main Gate", "Library", "Admin Block", "Cafeteria", "CS Lab", "Auditorium", "Hostel"};
    for (int i = 0; i < 7; i++) campus.addBuilding(names[i]);

    campus.addConnection("Main Gate", "Library");
    campus.addConnection("Main Gate", "Admin Block");
    campus.addConnection("Library", "CS Lab");
    campus.addConnection("Library", "Cafeteria");
    campus.addConnection("Admin Block", "Auditorium");
    campus.addConnection("Cafeteria", "Hostel");
    campus.addConnection("CS Lab", "Hostel");

    campus.displayAdjacencyList();
    campus.dfs("Main Gate");
    return 0;
}
