#include <bits/stdc++.h>
using namespace std;

// Simple DSU for Kruskal's
class DSU {
public:
    vector<int> parent, rank;
    
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    
    int find(int x) {
        if(parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    
    void unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        
        if(rx == ry) return;
        
        if(rank[rx] < rank[ry]) {
            parent[rx] = ry;
        }
        else if(rank[ry] < rank[rx]) {
            parent[ry] = rx;
        }
        else {
            parent[ry] = rx;
            rank[rx]++;
        }
    }
};

// Structure to store edges
struct Edge {
    int u, v, weight;
};

// Comparator for sorting edges
bool compareEdges(Edge a, Edge b) {
    return a.weight < b.weight;
}

// Function to take input from user
void takeInput(int &n, vector<Edge> &edges, vector<vector<pair<int, int>>> &adj) {
    cout << "Enter number of villages: ";
    cin >> n;
    
    int e;
    cout << "Enter number of possible pipe routes: ";
    cin >> e;
    
    cout << "\nEnter the routes in format: village1 village2 length\n";
    cout << "(Villages are numbered 0 to " << n-1 << ")\n\n";
    
    // Resize adjacency list
    adj.resize(n);
    
    for(int i = 0; i < e; i++) {
        Edge edge;
        cout << "Route " << i+1 << ": ";
        cin >> edge.u >> edge.v >> edge.weight;
        
        // Validate input
        if(edge.u < 0 || edge.u >= n || edge.v < 0 || edge.v >= n) {
            cout << "Invalid village number! Please enter again (0 to " << n-1 << ")\n";
            i--;
            continue;
        }
        
        if(edge.weight <= 0) {
            cout << "Invalid length! Please enter positive value\n";
            i--;
            continue;
        }
        
        edges.push_back(edge);
        adj[edge.u].push_back({edge.v, edge.weight});
        adj[edge.v].push_back({edge.u, edge.weight});
    }
}

// Function to print the network
void printNetwork(int n, vector<Edge> &edges) {
    cout << "\n====================================\n";
    cout << "        NETWORK INFORMATION\n";
    cout << "====================================\n";
    cout << "Number of villages: " << n << "\n";
    cout << "Number of routes: " << edges.size() << "\n\n";
    
    cout << "All possible connections:\n";
    cout << "------------------------\n";
    for(auto e : edges) {
        cout << "Village " << e.u << " -- Village " << e.v << " : " << e.weight << " km\n";
    }
    
    int totalCost = 0;
    for(auto e : edges) {
        totalCost += e.weight;
    }
    cout << "\nTotal cost if all routes built: " << totalCost << " km\n";
}

// DFS to check connectivity
void dfs(int node, vector<vector<pair<int, int>>> &adj, vector<bool> &visited) {
    visited[node] = true;
    for(auto neighbor : adj[node]) {
        if(!visited[neighbor.first]) {
            dfs(neighbor.first, adj, visited);
        }
    }
}

bool checkConnectivity(int n, vector<vector<pair<int, int>>> &adj) {
    if(n == 0) return true;
    
    vector<bool> visited(n, false);
    dfs(0, adj, visited);
    
    for(int i = 0; i < n; i++) {
        if(!visited[i]) {
            cout << "Village " << i << " is isolated!\n";
            return false;
        }
    }
    return true;
}

// Kruskal's Algorithm
void kruskalMST(int n, vector<Edge> edges) {
    cout << "\n====================================\n";
    cout << "      KRUSKAL'S ALGORITHM\n";
    cout << "====================================\n";
    
    // Sort edges by weight
    sort(edges.begin(), edges.end(), compareEdges);
    
    cout << "\nEdges sorted by weight:\n";
    for(auto e : edges) {
        cout << e.u << " - " << e.v << " : " << e.weight << " km\n";
    }
    
    DSU dsu(n);
    vector<Edge> mst;
    int totalCost = 0;
    
    cout << "\nProcessing edges:\n";
    cout << "-----------------\n";
    
    for(auto e : edges) {
        int u = e.u;
        int v = e.v;
        
        if(dsu.find(u) != dsu.find(v)) {
            dsu.unite(u, v);
            mst.push_back(e);
            totalCost += e.weight;
            cout << "✓ Added: " << u << " - " << v << " (" << e.weight << " km)\n";
        }
        else {
            cout << "✗ Skipped: " << u << " - " << v << " (would form cycle)\n";
        }
        
        if(mst.size() == n - 1) break;
    }
    
    // Print result
    cout << "\nFinal MST:\n";
    cout << "----------\n";
    
    if(mst.size() != n - 1) {
        cout << "ERROR: Cannot connect all villages!\n";
        cout << "Only " << mst.size() << " edges could be added.\n";
        cout << "The graph might be disconnected.\n";
        return;
    }
    
    cout << "Edges to construct:\n";
    for(auto e : mst) {
        cout << "  Village " << e.u << " -- Village " << e.v << " : " << e.weight << " km\n";
    }
    cout << "Minimum total length: " << totalCost << " km\n";
}

// Prim's Algorithm
void primMST(int n, vector<vector<pair<int, int>>> &adj) {
    cout << "\n====================================\n";
    cout << "        PRIM'S ALGORITHM\n";
    cout << "====================================\n";
    
    vector<bool> visited(n, false);
    vector<int> key(n, INT_MAX);
    vector<int> parent(n, -1);
    
    // Min heap: (weight, vertex)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    // Ask user for starting vertex
    int start;
    cout << "Enter starting village (0 to " << n-1 << "): ";
    cin >> start;
    
    if(start < 0 || start >= n) {
        cout << "Invalid start village! Using 0 as default.\n";
        start = 0;
    }
    
    key[start] = 0;
    pq.push({0, start});
    
    cout << "\nBuilding MST starting from Village " << start << ":\n";
    cout << "----------------------------------------\n";
    
    while(!pq.empty()) {
        int u = pq.top().second;
        int w = pq.top().first;
        pq.pop();
        
        if(visited[u]) continue;
        
        visited[u] = true;
        
        if(parent[u] != -1) {
            cout << "Added: Village " << parent[u] << " -- Village " << u << " (" << w << " km)\n";
        }
        else {
            cout << "Start: Village " << u << "\n";
        }
        
        for(auto neighbor : adj[u]) {
            int v = neighbor.first;
            int weight = neighbor.second;
            
            if(!visited[v] && weight < key[v]) {
                parent[v] = u;
                key[v] = weight;
                pq.push({key[v], v});
            }
        }
    }
    
    // Print result
    cout << "\nFinal MST:\n";
    cout << "----------\n";
    
    int totalCost = 0;
    bool possible = true;
    
    cout << "Edges to construct:\n";
    for(int i = 0; i < n; i++) {
        if(i != start && parent[i] != -1) {
            cout << "  Village " << parent[i] << " -- Village " << i << " : " << key[i] << " km\n";
            totalCost += key[i];
        }
        else if(i != start && parent[i] == -1) {
            possible = false;
        }
    }
    
    if(!possible) {
        cout << "\nERROR: Some villages cannot be reached from Village " << start << "!\n";
        cout << "The graph might be disconnected.\n";
        return;
    }
    
    cout << "Minimum total length: " << totalCost << " km\n";
}

// Compare both algorithms
void compareResults(int n, vector<Edge> edges, vector<vector<pair<int, int>>> &adj) {
    cout << "\n====================================\n";
    cout << "      COMPARING ALGORITHMS\n";
    cout << "====================================\n";
    
    // Kruskal's
    cout << "\n1. Running Kruskal's Algorithm...\n";
    vector<Edge> edgesCopy = edges;
    sort(edgesCopy.begin(), edgesCopy.end(), compareEdges);
    
    DSU dsu(n);
    vector<Edge> mstKruskal;
    int costKruskal = 0;
    
    for(auto e : edgesCopy) {
        if(dsu.find(e.u) != dsu.find(e.v)) {
            dsu.unite(e.u, e.v);
            mstKruskal.push_back(e);
            costKruskal += e.weight;
        }
    }
    
    // Prim's
    cout << "\n2. Running Prim's Algorithm...\n";
    vector<bool> visited(n, false);
    vector<int> key(n, INT_MAX);
    vector<int> parent(n, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    key[0] = 0;
    pq.push({0, 0});
    int costPrim = 0;
    
    while(!pq.empty()) {
        int u = pq.top().second;
        pq.pop();
        
        if(visited[u]) continue;
        visited[u] = true;
        
        if(parent[u] != -1) {
            costPrim += key[u];
        }
        
        for(auto neighbor : adj[u]) {
            int v = neighbor.first;
            int weight = neighbor.second;
            
            if(!visited[v] && weight < key[v]) {
                parent[v] = u;
                key[v] = weight;
                pq.push({key[v], v});
            }
        }
    }
    
    // Display comparison
    cout << "\nResults:\n";
    cout << "--------\n";
    cout << "Kruskal's Algorithm:\n";
    cout << "  Total cost: " << costKruskal << " km\n";
    cout << "  Number of edges: " << mstKruskal.size() << "\n\n";
    
    cout << "Prim's Algorithm:\n";
    cout << "  Total cost: " << costPrim << " km\n";
    
    if(costKruskal == costPrim) {
        cout << "\n✓ Both algorithms give the same minimum cost!\n";
    }
    else {
        cout << "\n✗ Different costs (should not happen for MST)\n";
    }
}

// Calculate and display savings
void calculateSavings(vector<Edge> &edges, int n) {
    int totalAll = 0;
    for(auto e : edges) {
        totalAll += e.weight;
    }
    
    // Get MST cost using Kruskal's
    vector<Edge> edgesCopy = edges;
    sort(edgesCopy.begin(), edgesCopy.end(), compareEdges);
    
    DSU dsu(n);
    int mstCost = 0;
    
    for(auto e : edgesCopy) {
        if(dsu.find(e.u) != dsu.find(e.v)) {
            dsu.unite(e.u, e.v);
            mstCost += e.weight;
        }
    }
    
    cout << "\n====================================\n";
    cout << "         COST ANALYSIS\n";
    cout << "====================================\n";
    cout << "Cost to build all routes: " << totalAll << " km\n";
    cout << "Minimum spanning tree cost: " << mstCost << " km\n";
    cout << "Length saved: " << totalAll - mstCost << " km\n";
    
    if(totalAll > 0) {
        float savings = ((float)(totalAll - mstCost) / totalAll) * 100;
        cout << "Savings percentage: " << savings << "%\n";
    }
}

// Menu for user interaction
void showMenu() {
    cout << "\n====================================\n";
    cout << "  WATER PIPELINE NETWORK - MST\n";
    cout << "====================================\n";
    cout << "1. Enter network data\n";
    cout << "2. Display network\n";
    cout << "3. Check connectivity\n";
    cout << "4. Run Kruskal's Algorithm\n";
    cout << "5. Run Prim's Algorithm\n";
    cout << "6. Compare both algorithms\n";
    cout << "7. Show cost analysis\n";
    cout << "8. Run all algorithms\n";
    cout << "9. Exit\n";
    cout << "====================================\n";
    cout << "Enter your choice: ";
}

int main() {
    int n = 0;
    vector<Edge> edges;
    vector<vector<pair<int, int>>> adj;
    bool dataEntered = false;
    
    while(true) {
        showMenu();
        
        int choice;
        cin >> choice;
        
        switch(choice) {
            case 1: {
                // Clear previous data
                edges.clear();
                adj.clear();
                
                takeInput(n, edges, adj);
                dataEntered = true;
                cout << "\nData entered successfully!\n";
                break;
            }
            
            case 2: {
                if(!dataEntered) {
                    cout << "\nPlease enter network data first (Option 1)\n";
                    break;
                }
                printNetwork(n, edges);
                break;
            }
            
            case 3: {
                if(!dataEntered) {
                    cout << "\nPlease enter network data first (Option 1)\n";
                    break;
                }
                cout << "\nChecking connectivity...\n";
                if(checkConnectivity(n, adj)) {
                    cout << "✓ All villages are connected!\n";
                }
                else {
                    cout << "✗ Some villages are not connected!\n";
                }
                break;
            }
            
            case 4: {
                if(!dataEntered) {
                    cout << "\nPlease enter network data first (Option 1)\n";
                    break;
                }
                kruskalMST(n, edges);
                break;
            }
            
            case 5: {
                if(!dataEntered) {
                    cout << "\nPlease enter network data first (Option 1)\n";
                    break;
                }
                primMST(n, adj);
                break;
            }
            
            case 6: {
                if(!dataEntered) {
                    cout << "\nPlease enter network data first (Option 1)\n";
                    break;
                }
                compareResults(n, edges, adj);
                break;
            }
            
            case 7: {
                if(!dataEntered) {
                    cout << "\nPlease enter network data first (Option 1)\n";
                    break;
                }
                calculateSavings(edges, n);
                break;
            }
            
            case 8: {
                if(!dataEntered) {
                    cout << "\nPlease enter network data first (Option 1)\n";
                    break;
                }
                cout << "\nRunning all algorithms...\n";
                cout << "========================\n";
                
                printNetwork(n, edges);
                checkConnectivity(n, adj);
                kruskalMST(n, edges);
                primMST(n, adj);
                compareResults(n, edges, adj);
                calculateSavings(edges, n);
                break;
            }
            
            case 9: {
                cout << "\nThank you for using the program!\n";
                return 0;
            }
            
            default: {
                cout << "\nInvalid choice! Please enter 1-9.\n";
                break;
            }
        }
    }
    
    return 0;
}