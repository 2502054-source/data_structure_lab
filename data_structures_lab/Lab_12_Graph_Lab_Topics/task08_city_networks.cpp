// Task 8: City Transportation Networks (connected components)
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
private:
    vector<string> cities;
    vector<vector<int>> adj;

    int indexOf(const string& name) {
        for (int i = 0; i < (int)cities.size(); i++)
            if (cities[i] == name) return i;
        return -1;
    }

    void dfs(int u, vector<bool>& visited, vector<int>& component) {
        visited[u] = true;
        component.push_back(u);
        for (int v : adj[u])
            if (!visited[v]) dfs(v, visited, component);
    }

public:
    void addCity(const string& n) { cities.push_back(n); adj.push_back(vector<int>()); }

    void addRoad(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        adj[i].push_back(j);
        adj[j].push_back(i);
    }

    void findNetworks() {
        vector<bool> visited(cities.size(), false);
        int count = 0;
        for (int i = 0; i < (int)cities.size(); i++) {
            if (!visited[i]) {
                vector<int> component;
                dfs(i, visited, component);
                count++;
                cout << "Network " << count << ": ";
                for (int k = 0; k < (int)component.size(); k++) {
                    cout << cities[component[k]];
                    if (k + 1 < (int)component.size()) cout << ", ";
                }
                cout << "\n";
            }
        }
        cout << "\nTotal number of separate transportation networks = " << count << "\n";
    }
};

int main() {
    Graph g;
    string names[7] = {"Islamabad", "Rawalpindi", "Peshawar", "Lahore", "Multan", "Karachi", "Hyderabad"};
    for (int i = 0; i < 7; i++) g.addCity(names[i]);

    g.addRoad("Islamabad", "Rawalpindi");
    g.addRoad("Rawalpindi", "Peshawar");
    g.addRoad("Lahore", "Multan");
    g.addRoad("Karachi", "Hyderabad");

    g.findNetworks();
    return 0;
}
