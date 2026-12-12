// Task 11: Finding Friends at Different Levels (BFS using a queue)
#include <iostream>
#include <vector>
#include <queue>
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

public:
    void addUser(const string& n) { users.push_back(n); adj.push_back(vector<int>()); }

    void addFriendship(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        adj[i].push_back(j);
        adj[j].push_back(i);
    }

    void bfs(const string& startName) {
        int start = indexOf(startName);
        if (start == -1) { cout << "User not found!\n"; return; }

        vector<bool> visited(users.size(), false);
        vector<int> level(users.size(), 0);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS from " << startName << " (level by level):\n";
        int currentLevel = -1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (level[u] != currentLevel) {
                currentLevel = level[u];
                if (currentLevel == 0)      cout << "  Level 0 (the user):         ";
                else if (currentLevel == 1) cout << "\n  Level 1 (direct friends):   ";
                else if (currentLevel == 2) cout << "\n  Level 2 (friends of friends): ";
                else                        cout << "\n  Level " << currentLevel << " (" << currentLevel << " steps away):     ";
            }
            cout << users[u] << " ";
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    level[v] = level[u] + 1;
                    q.push(v);
                }
            }
        }
        cout << "\n";
    }
};

int main() {
    Graph g;
    string names[7] = {"Ali", "Sara", "Hina", "Omar", "Zain", "Bilal", "Maria"};
    for (int i = 0; i < 7; i++) g.addUser(names[i]);

    g.addFriendship("Ali", "Sara");
    g.addFriendship("Ali", "Hina");
    g.addFriendship("Sara", "Omar");
    g.addFriendship("Hina", "Zain");
    g.addFriendship("Omar", "Bilal");
    g.addFriendship("Zain", "Maria");

    g.bfs("Ali");
    return 0;
}
