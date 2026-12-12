// Task 3: Computer Network Using Adjacency Matrix (4 x 4)
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Graph {
private:
    static const int N = 4;
    int matrix[N][N];
    string labels[N];

public:
    Graph() {
        for (int i = 0; i < N; i++) {
            labels[i] = "PC" + to_string(i + 1);
            for (int j = 0; j < N; j++) matrix[i][j] = 0;   // no connections yet
        }
    }

    void addConnection(int a, int b) {        // computers numbered 1..4
        if (a < 1 || a > N || b < 1 || b > N) { cout << "Invalid computer!\n"; return; }
        matrix[a - 1][b - 1] = 1;
        matrix[b - 1][a - 1] = 1;             // undirected
    }

    void display() {
        cout << "Adjacency Matrix (1 = connected, 0 = not connected)\n\n";
        cout << setw(6) << " ";
        for (int j = 0; j < N; j++) cout << setw(6) << labels[j];
        cout << "\n";
        for (int i = 0; i < N; i++) {
            cout << setw(6) << labels[i];
            for (int j = 0; j < N; j++) cout << setw(6) << matrix[i][j];
            cout << "\n";
        }
    }
};

int main() {
    Graph lab;
    lab.addConnection(1, 2);
    lab.addConnection(1, 3);
    lab.addConnection(2, 4);
    lab.addConnection(3, 4);

    lab.display();
    return 0;
}
