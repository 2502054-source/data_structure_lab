// Task 12: Hospital Department Navigation (BFS using a queue)
#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

class Graph {
private:
    vector<string> depts;
    vector<vector<int>> adj;

    int indexOf(const string& name) {
        for (int i = 0; i < (int)depts.size(); i++)
            if (depts[i] == name) return i;
        return -1;
    }

public:
    void addDepartment(const string& n) { depts.push_back(n); adj.push_back(vector<int>()); }

    void addPathway(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        adj[i].push_back(j);
        adj[j].push_back(i);
    }

    void bfs(const string& startName) {
        int start = indexOf(startName);
        if (start == -1) { cout << "Department not found!\n"; return; }

        vector<bool> visited(depts.size(), false);
        queue<int> q;
        visited[start] = true;
        q.push(start);

        cout << "BFS visiting order starting from " << startName << ":\n";
        int step = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << "  " << step++ << ". " << depts[u] << "\n";
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }
};

int main() {
    Graph hospital;
    string names[7] = {"Reception", "Emergency", "OPD", "Pharmacy", "Radiology", "Laboratory", "Surgery"};
    for (int i = 0; i < 7; i++) hospital.addDepartment(names[i]);

    hospital.addPathway("Reception", "Emergency");
    hospital.addPathway("Reception", "OPD");
    hospital.addPathway("Reception", "Pharmacy");
    hospital.addPathway("Emergency", "Radiology");
    hospital.addPathway("OPD", "Laboratory");
    hospital.addPathway("Radiology", "Surgery");

    hospital.bfs("Reception");
    return 0;
}
