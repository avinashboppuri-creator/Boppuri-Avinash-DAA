#include <iostream>
#include <vector>
#include <algorithm> // For using sort()

using namespace std;

// Structure to represent a weighted edge between two vertices
struct Edge {
    int src;
    int dest;
    int weight;
};

// Comparator function to sort edges in ascending order of their weight
bool compareEdges(Edge a, Edge b) {
    return a.weight < b.weight;
}

// Helper function to find the root leader (parent) of a vertex's group
int findParent(int vertex, vector<int>& parent) {
    if (parent[vertex] == vertex) {
        return vertex;
    }
    // Path compression: directly connect the vertex to its root leader
    return parent[vertex] = findParent(parent[vertex], parent);
}

// Function to construct and print the Minimum Spanning Tree using Kruskal's Algorithm
void kruskalMST(vector<Edge>& edges, int V) {
    // Step 1: Sort all edges from smallest weight to largest weight
    sort(edges.begin(), edges.end(), compareEdges);

    // Step 2: Create a parent array where every vertex starts in its own separate group
    vector<int> parent(V);
    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }

    vector<Edge> mst; // Stores the final selected edges
    int totalCost = 0;

    // Step 3: Loop through all sorted edges
    for (Edge currentEdge : edges) {
        // Find the group leaders for both endpoints of the current edge
        int rootSrc = findParent(currentEdge.src, parent);
        int rootDest = findParent(currentEdge.dest, parent);

        // If they belong to different groups, adding this edge will NOT form a cycle
        if (rootSrc != rootDest) {
            mst.push_back(currentEdge);
            totalCost += currentEdge.weight;

            // Merge the two groups together
            parent[rootSrc] = rootDest;
        }

        // Optimization: Stop early once we have collected (V - 1) edges
        if (mst.size() == V - 1) {
            break;
        }
    }

    // Print the final MST edges and total minimum cost
    cout << "Edge \tWeight\n";
    for (Edge e : mst) {
        cout << e.src << " - " << e.dest << " \t" << e.weight << "\n";
    }
    cout << "Total Minimum Cost: " << totalCost << endl;
}

int main() {
    int V = 5; // Number of vertices (0 to 4)

    // List of edges: {source, destination, weight}
    // (Same graph as the Prim's example for easy comparison)
    vector<Edge> edges = {
        {0, 1, 2},
        {0, 3, 6},
        {1, 2, 3},
        {1, 3, 8},
        {1, 4, 5},
        {2, 4, 7},
        {3, 4, 9}
    };

    kruskalMST(edges, V);

    return 0;
}
