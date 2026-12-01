#include <iostream>
#include <vector>
#include <algorithm> // For using min()

using namespace std;

// Define a large number as infinity (avoiding INT_MAX to prevent overflow when adding)
const int INF = 1e9;

// Function to run Floyd-Warshall algorithm and print the shortest distance matrix
void floydWarshall(vector<vector<int>>& graph, int V) {
    // Create a 2D distance matrix initialized with the input graph's weights
    vector<vector<int>> dist = graph;

    // 'k' is the intermediate vertex we are testing as a shortcut
    for (int k = 0; k < V; k++) {
        
        // 'i' is the starting (source) vertex
        for (int i = 0; i < V; i++) {
            
            // 'j' is the ending (destination) vertex
            for (int j = 0; j < V; j++) {
                
                // Check if going from i -> k and k -> j is a valid path (not infinity)
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    // If going through 'k' is shorter than the direct path i -> j, update it
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    // Print the final shortest distance matrix
    cout << "Shortest distances between every pair of vertices:\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF) {
                cout << "INF\t";
            } else {
                cout << dist[i][j] << "\t";
            }
        }
        cout << "\n";
    }
}

int main() {
    int V = 4; // Number of vertices (0 to 3)

    // Adjacency matrix of a directed weighted graph
    // INF means there is no direct edge between the two vertices
    vector<vector<int>> graph = {
        {0,   5,  INF, 10},
        {INF, 0,   3, INF},
        {INF, INF, 0,   1},
        {INF, INF, INF, 0}
    };

    floydWarshall(graph, V);

    return 0;
}
