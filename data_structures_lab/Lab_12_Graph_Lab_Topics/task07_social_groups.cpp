// Task 7: Separate Social Groups (connected components)
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
private:
    vector<string> users;
    vector<vector<int>> adj;

    int indexOf(const string& name) {
        for (int i = 0; i < (int)users.size(); i++)
            if (users[i] == name) return i;
        return -1;
    }

    void dfs(int u, vector<bool>& visited, vector<int>& group) {
        visited[u] = true;
        group.push_back(u);
        for (int v : adj[u])
            if (!visited[v]) dfs(v, visited, group);
    }

public:
    void addUser(const string& n) { users.push_back(n); adj.push_back(vector<int>()); }

    void addFriendship(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        adj[i].push_back(j);
        adj[j].push_back(i);
    }

    void findGroups() {
        vector<bool> visited(users.size(), false);
        int count = 0;
        for (int i = 0; i < (int)users.size(); i++) {
            if (!visited[i]) {                  // new unvisited user = new group
                vector<int> group;
                dfs(i, visited, group);
                count++;
                cout << "Group " << count << ": ";
                for (int k = 0; k < (int)group.size(); k++) {
                    cout << users[group[k]];
                    if (k + 1 < (int)group.size()) cout << ", ";
                }
                cout << "\n";
            }
        }
        cout << "\nTotal number of separate friend groups = " << count << "\n";
    }
};

int main() {
    Graph g;
    string names[8] = {"Ali", "Sara", "Hina", "Omar", "Zain", "Bilal", "Maria", "Noor"};
    for (int i = 0; i < 8; i++) g.addUser(names[i]);

    g.addFriendship("Ali", "Sara");
    g.addFriendship("Sara", "Hina");
    g.addFriendship("Omar", "Zain");
    g.addFriendship("Zain", "Bilal");
    g.addFriendship("Bilal", "Maria");
    // Noor has no friends yet -> forms a group on her own

    g.findGroups();
    return 0;
}
