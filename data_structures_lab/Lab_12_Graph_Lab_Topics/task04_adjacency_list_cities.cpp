// Task 4: City Road Network Using Adjacency List
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
private:
    vector<string> cities;
    vector<vector<int>> adjList;       // adjacency list

    int indexOf(const string& name) {
        for (int i = 0; i < (int)cities.size(); i++)
            if (cities[i] == name) return i;
        return -1;
    }

public:
    void addCity(const string& name) {
        cities.push_back(name);
        adjList.push_back(vector<int>());
    }

    void addRoad(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        if (i == -1 || j == -1) { cout << "City not found!\n"; return; }
        adjList[i].push_back(j);
        adjList[j].push_back(i);
    }

    void display() {
        cout << "Adjacency List of Cities:\n\n";
        for (int i = 0; i < (int)cities.size(); i++) {
            cout << cities[i] << " -> ";
            for (int k = 0; k < (int)adjList[i].size(); k++) {
                cout << cities[adjList[i][k]];
                if (k + 1 < (int)adjList[i].size()) cout << " -> ";
            }
            cout << "\n";
        }
    }
};

int main() {
    Graph g;
    g.addCity("Islamabad");
    g.addCity("Lahore");
    g.addCity("Karachi");
    g.addCity("Peshawar");
    g.addCity("Quetta");

    g.addRoad("Islamabad", "Lahore");
    g.addRoad("Islamabad", "Peshawar");
    g.addRoad("Lahore", "Karachi");
    g.addRoad("Karachi", "Quetta");
    g.addRoad("Peshawar", "Quetta");

    g.display();
    return 0;
}
