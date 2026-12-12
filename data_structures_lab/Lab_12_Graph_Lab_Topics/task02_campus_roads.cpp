// Task 2: University Campus Road Network (undirected graph)
#include <iostream>
#include <vector>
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
    void addBuilding(const string& name) {
        buildings.push_back(name);
        adj.push_back(vector<int>());
    }

    void addRoad(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        if (i == -1 || j == -1) { cout << "Building not found!\n"; return; }
        adj[i].push_back(j);
        adj[j].push_back(i);
    }

    void display() {
        cout << "Campus Buildings:\n";
        for (int i = 0; i < (int)buildings.size(); i++)
            cout << "  - " << buildings[i] << "\n";

        cout << "\nRoads (connections):\n";
        for (int i = 0; i < (int)buildings.size(); i++) {
            cout << "  " << buildings[i] << " <--> ";
            for (int k = 0; k < (int)adj[i].size(); k++) {
                cout << buildings[adj[i][k]];
                if (k + 1 < (int)adj[i].size()) cout << ", ";
            }
            cout << "\n";
        }
    }
};

int main() {
    Graph campus;
    campus.addBuilding("Library");
    campus.addBuilding("Admin Block");
    campus.addBuilding("Cafeteria");
    campus.addBuilding("CS Lab");
    campus.addBuilding("Auditorium");

    campus.addRoad("Library", "Admin Block");
    campus.addRoad("Library", "CS Lab");
    campus.addRoad("Admin Block", "Cafeteria");
    campus.addRoad("Cafeteria", "Auditorium");
    campus.addRoad("CS Lab", "Auditorium");

    campus.display();
    return 0;
}
