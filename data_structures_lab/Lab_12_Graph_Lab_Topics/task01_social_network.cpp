// Task 1: Social Media Friendship Network (undirected graph)
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
private:
    vector<string> users;          // vertices
    vector<vector<int>> adj;       // adjacency list

    int indexOf(const string& name) {
        for (int i = 0; i < (int)users.size(); i++)
            if (users[i] == name) return i;
        return -1;
    }

public:
    void addUser(const string& name) {
        users.push_back(name);
        adj.push_back(vector<int>());
    }

    void addFriendship(const string& a, const string& b) {
        int i = indexOf(a), j = indexOf(b);
        if (i == -1 || j == -1) { cout << "User not found!\n"; return; }
        adj[i].push_back(j);       // undirected: add both directions
        adj[j].push_back(i);
    }

    void display() {
        cout << "Users in the network:\n";
        for (int i = 0; i < (int)users.size(); i++)
            cout << "  " << i + 1 << ". " << users[i] << "\n";

        cout << "\nFriendships:\n";
        for (int i = 0; i < (int)users.size(); i++) {
            cout << "  " << users[i] << " is friends with: ";
            for (int k = 0; k < (int)adj[i].size(); k++) {
                cout << users[adj[i][k]];
                if (k + 1 < (int)adj[i].size()) cout << ", ";
            }
            cout << "\n";
        }
    }
};

int main() {
    Graph g;
    g.addUser("Alice");
    g.addUser("Bob");
    g.addUser("Charlie");
    g.addUser("Diana");
    g.addUser("Ethan");

    g.addFriendship("Alice", "Bob");
    g.addFriendship("Alice", "Charlie");
    g.addFriendship("Bob", "Diana");
    g.addFriendship("Charlie", "Diana");
    g.addFriendship("Diana", "Ethan");

    g.display();
    return 0;
}
