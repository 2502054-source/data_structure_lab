
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
private:
    vector< pair<int, int> > adj[4];

public:
    void addEdge(int u, int v, int weight) {
        adj[u].push_back(make_pair(v, weight));
        adj[v].push_back(make_pair(u, weight));
    }

    void shortestPath(int start, int destination) {
        int dist[4];
        int parent[4];

        for (int i = 0; i < 4; i++) {
            dist[i] = INT_MAX;
            parent[i] = -1;
        }

        priority_queue<
            pair<int, int>,
            vector< pair<int, int> >,
            greater< pair<int, int> >
        > pq;

        dist[start] = 0;
        pq.push(make_pair(0, start));

        while (!pq.empty()) {
            int currentDist = pq.top().first;
            int current = pq.top().second;
            pq.pop();

            if (currentDist > dist[current]) {
                continue;
            }

            for (int i = 0; i < adj[current].size(); i++) {
                int next = adj[current][i].first;
                int weight = adj[current][i].second;

                int newDist = currentDist + weight;

                if (newDist < dist[next]) {
                    dist[next] = newDist;
                    parent[next] = current;
                    pq.push(make_pair(newDist, next));
                }
            }
        }

        if (dist[destination] == INT_MAX) {
            cout << "No path found!";
            return;
        }

        vector<int> path;

        for (int v = destination; v != -1; v = parent[v]) {
            path.push_back(v);
        }

        reverse(path.begin(), path.end());

        cout << "Shortest Path: ";

        for (int i = 0; i < path.size(); i++) {
            cout << char('A' + path[i]) << " ";
        }

        cout << "\nTotal Distance: "
             << dist[destination] << " km";
    }
};

int main() {
    Graph g;

    g.addEdge(0, 1, 5);
    g.addEdge(1, 2, 4);
    g.addEdge(0, 3, 3);
    g.addEdge(3, 2, 2);
    g.addEdge(1, 3, 2);

    g.shortestPath(0, 2);

    return 0;
}

