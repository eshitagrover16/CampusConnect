
#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

const int N = 7;
const int INF = 9999;

string places[N] = {
    "Main Block", "CSE Block", "AI Lab",
    "Library", "Hostel", "Canteen", "Auditorium"
};

int graph[N][N] = {
    {0, 4, 0, 3, 0, 0, 0},
    {4, 0, 2, 0, 6, 0, 0},
    {0, 2, 0, 0, 0, 0, 4},
    {3, 0, 0, 0, 0, 5, 6},
    {0, 6, 0, 0, 0, 2, 0},
    {0, 0, 0, 5, 2, 0, 3},
    {0, 0, 4, 6, 0, 3, 0}
};

// Display campus locations
void displayCampus() {
    cout << "\nCampus Locations:\n";

    for (int i = 0; i < N; i++) {
        cout << i << ". " << places[i] << endl;
    }
}

// BFS
void BFS(int start) {
    bool visited[N] = {};
    queue<int> q;

    q.push(start);
    visited[start] = true;

    cout << "\nBFS: ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << places[u] << " -> ";

        for (int v = 0; v < N; v++) {
            if (graph[u][v] && !visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    cout << "END\n";
}

// DFS
void DFS(int u, bool visited[]) {
    visited[u] = true;

    cout << places[u] << " -> ";

    for (int v = 0; v < N; v++) {
        if (graph[u][v] && !visited[v]) {
            DFS(v, visited);
        }
    }
}

// Dijkstra's Algorithm
void dijkstra(int src, int dest) {
    int dist[N], parent[N];
    bool visited[N] = {};

    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int i = 0; i < N; i++) {
        int u = -1;

        for (int j = 0; j < N; j++) {
            if (!visited[j] &&
                (u == -1 || dist[j] < dist[u])) {
                u = j;
            }
        }

        if (u == -1 || dist[u] == INF)
            break;

        visited[u] = true;

        for (int v = 0; v < N; v++) {
            if (graph[u][v] && !visited[v] &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    if (dist[dest] == INF) {
        cout << "No path found!\n";
        return;
    }

    vector<int> path;

    for (int v = dest; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    cout << "\nShortest Route: ";

    for (int i = path.size() - 1; i >= 0; i--) {
        cout << places[path[i]];

        if (i != 0)
            cout << " -> ";
    }

    cout << "\nDistance: " << dist[dest] << " km\n";
}

// Prim's Algorithm
void prim() {
    bool visited[N] = {};
    int total = 0;

    visited[0] = true;

    cout << "\nMinimum Campus Network:\n";

    for (int i = 0; i < N - 1; i++) {
        int minCost = INF;
        int u = -1, v = -1;

        for (int j = 0; j < N; j++) {
            if (visited[j]) {
                for (int k = 0; k < N; k++) {
                    if (!visited[k] && graph[j][k] &&
                        graph[j][k] < minCost) {

                        minCost = graph[j][k];
                        u = j;
                        v = k;
                    }
                }
            }
        }

        if (v == -1) {
            cout << "Campus is disconnected!\n";
            return;
        }

        visited[v] = true;
        total += minCost;

        cout << places[u] << " - " << places[v]
             << " : " << minCost << " km\n";
    }

    cout << "Total Cost: " << total << " km\n";
}

// Main Module 6
void runModule6() {
    int choice, start, dest;

    do {
        cout << "\n===== CAMPUS NAVIGATION =====\n";
        cout << "1. Display Campus Map\n";
        cout << "2. BFS - Reachable Locations\n";
        cout << "3. DFS - Explore Campus\n";
        cout << "4. Dijkstra - Shortest Route\n";
        cout << "5. Prim - Minimum Campus Network\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayCampus();
                break;

            case 2:
                displayCampus();

                cout << "Enter starting location: ";
                cin >> start;

                if (start >= 0 && start < N)
                    BFS(start);
                else
                    cout << "Invalid location!\n";

                break;

            case 3: {
                bool visited[N] = {};

                displayCampus();

                cout << "Enter starting location: ";
                cin >> start;

                if (start >= 0 && start < N) {
                    cout << "\nDFS: ";
                    DFS(start, visited);
                    cout << "END\n";
                }
                else {
                    cout << "Invalid location!\n";
                }

                break;
            }

            case 4:
                displayCampus();

                cout << "Enter source and destination: ";
                cin >> start >> dest;

                if (start >= 0 && start < N &&
                    dest >= 0 && dest < N) {
                    dijkstra(start, dest);
                }
                else {
                    cout << "Invalid location!\n";
                }

                break;

            case 5:
                prim();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}
