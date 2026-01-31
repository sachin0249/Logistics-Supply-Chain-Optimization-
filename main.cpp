#include <iostream>
using namespace std;

#define INF 9999   // Represents infinity (no connection)

class Graph {
public:
    int cost[10][10];   // adjacency matrix
    int n;              // number of nodes (warehouses + retail stores)

    // Function to input graph details
    void input() {
        cout << "\nEnter number of locations (nodes): ";
        cin >> n;

        cout << "\nEnter cost matrix (Enter 0 for same location and INF(9999) for no direct path):\n";
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                cin >> cost[i][j];
            }
        }
    }

    // Dijkstra's Algorithm
    void dijkstra(int source) {
        int dist[10], visited[10];
        
        // Initialize distance array and visited array
        for(int i = 0; i < n; i++) {
            dist[i] = cost[source][i]; // initial distances from source
            visited[i] = 0;            // mark all nodes as unvisited
        }

        dist[source] = 0; // Distance from source to itself = 0
        visited[source] = 1;

        // Repeat for (n-1) nodes
        for(int count = 1; count < n; count++) {
            int min = INF, u = -1;

            // Find the unvisited node with minimum distance
            for(int i = 0; i < n; i++) {
                if(visited[i] == 0 && dist[i] < min) {
                    min = dist[i];
                    u = i;
                }
            }

            visited[u] = 1; // Mark found node as visited

            // Update distances of neighbors of u
            for(int v = 0; v < n; v++) {
                if(visited[v] == 0 && dist[u] + cost[u][v] < dist[v]) {
                    dist[v] = dist[u] + cost[u][v];
                }
            }
        }

        // Display shortest path results
        cout << "\nShortest delivery cost from warehouse " << source << ":\n";
        for(int i = 0; i < n; i++) {
            cout << "To location " << i << " = " << dist[i] << endl;
        }
    }
};

// ------------------ MAIN MENU DRIVEN PROGRAM ------------------
int main() {
    Graph g;
    int choice, warehouse;

    g.input(); // Take graph input once

    do {
        cout << "\n========== MENU ==========";
        cout << "\n1. Compute Shortest Delivery Path";
        cout << "\n2. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "\nEnter Warehouse (Source Node Index): ";
                cin >> warehouse;
                g.dijkstra(warehouse);
                break;

            case 2:
                cout << "\nExiting Program...";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.";
        }
    } while(choice != 2);

    return 0;
}