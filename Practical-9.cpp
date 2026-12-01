#include <iostream>
#include <vector>
#include <climits> // For using INT_MAX

using namespace std;

// Helper function to find the unvisited vertex with the smallest key (edge weight)
int findMinVertex(vector<int>& key, vector<bool>& inMST, int V) {
    int minVal = INT_MAX;
    int minIndex = -1;

    for (int v = 0; v < V; v++) {
        // Look only at vertices not yet in the MST that have a smaller weight
        if (!inMST[v] && key[v] < minVal) {
            minVal = key[v];
            minIndex = v;
        }
    }
    return minIndex;
}

// Function to construct and print the Minimum Spanning Tree using Prim's Algorithm
void primMST(vector<vector<int>>& graph, int V) {
    // Stores the constructed MST (parent[i] holds the parent node of vertex 'i')
    vector<int> parent(V, -1);

    // Stores the minimum weight edge needed to connect each vertex to the MST
    vector<int> key(V, INT_MAX);

    // Keeps track of vertices already included in the MST
    vector<bool> inMST(V, false);

    // Always start from the first vertex (index 0)
    key[0] = 0;

    // An MST with V vertices will always have (V - 1) edges
    for (int count = 0; count < V - 1; count++) {
        
        // Step 1: Pick the cheapest unvisited vertex connected to our growing tree
        int u = findMinVertex(key, inMST, V);

        // Step 2: Add this picked vertex to the MST
        inMST[u] = true;

        // Step 3: Check all neighbors 'v' of the newly added vertex 'u'
        for (int v = 0; v < V; v++) {
            // Update key[v] only if:
            // 1. There is an edge between u and v (graph[u][v] != 0)
            // 2. Vertex v is not yet in the MST
            // 3. The new edge weight is smaller than the current best known weight for v
            if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    // Print the final MST edges and total minimum cost
    int totalCost = 0;
    cout << "Edge \tWeight\n";
    for (int i = 1; i < V; i++) {
        cout << parent[i] << " - " << i << " \t" << graph[i][parent[i]] << "\n";
        totalCost += graph[i][parent[i]];
    }
    cout << "Total Minimum Cost: " << totalCost << endl;
}

int main() {
    int V = 5; // Number of vertices

    // Adjacency matrix representation of a weighted undirected graph
    // 0 means there is no direct edge between the two vertices
    vector<vector<int>> graph = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };

    primMST(graph, V);

    return 0;
}
