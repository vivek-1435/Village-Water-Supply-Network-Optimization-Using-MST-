
#include <bits/stdc++.h>
using namespace std;

// Store connection between two villages
struct Edge {
    int u, v, weight;
};

// Find the parent of a village
int findParent(vector<int>& parent, int x) {
    if (parent[x] != x)
        parent[x] = findParent(parent, parent[x]);

    return parent[x];
}

// Check whether two villages belong to different groups
bool unite(vector<int>& parent, int u, int v) {
    int p1 = findParent(parent, u);
    int p2 = findParent(parent, v);

    if (p1 == p2)
        return false;

    parent[p1] = p2;
    return true;
}

// Kruskal's Algorithm
vector<Edge> kruskal(int n, vector<Edge> edges) {

    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) {
             return a.weight < b.weight;
         });

    vector<int> parent(n);

    for (int i = 0; i < n; i++)
        parent[i] = i;

    vector<Edge> result;
    int total = 0;

    cout << "\nKruskal's Algorithm\n";

    for (auto e : edges) {

        if (unite(parent, e.u, e.v)) {

            result.push_back(e);
            total += e.weight;

            cout << e.u << " - " << e.v
                 << " : " << e.weight << " km\n";
        }
    }

    if (result.size() != n - 1) {
        cout << "Cannot connect all villages!\n";
        return {};
    }

    cout << "Minimum pipeline length: "
         << total << " km\n";

    return result;
}

// Prim's Algorithm
vector<Edge> prim(int n, vector<vector<pair<int, int>>>& adj) {

    vector<int> distance(n, INT_MAX);
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);

    distance[0] = 0;

    cout << "\nPrim's Algorithm\n";

    for (int i = 0; i < n; i++) {

        int u = -1;

        // Find the nearest unvisited village
        for (int j = 0; j < n; j++) {

            if (!visited[j] &&
                (u == -1 || distance[j] < distance[u])) {
                u = j;
            }
        }

        // Remaining villages cannot be reached
        if (u == -1 || distance[u] == INT_MAX)
            break;

        visited[u] = true;

        // Update distances of connected villages
        for (auto p : adj[u]) {

            int v = p.first;
            int weight = p.second;

            if (!visited[v] && weight < distance[v]) {
                distance[v] = weight;
                parent[v] = u;
            }
        }
    }

    vector<Edge> result;
    int total = 0;

    for (int i = 1; i < n; i++) {

        if (parent[i] == -1) {
            cout << "Cannot connect all villages!\n";
            return {};
        }

        result.push_back({parent[i], i, distance[i]});
        total += distance[i];

        cout << parent[i] << " - " << i
             << " : " << distance[i] << " km\n";
    }

    cout << "Minimum pipeline length: "
         << total << " km\n";

    return result;
}

// Check whether all villages are connected
bool checkConnectivity(int n,
                       vector<vector<pair<int, int>>>& adj) {

    vector<bool> visited(n, false);
    queue<int> q;

    q.push(0);
    visited[0] = true;

    while (!q.empty()) {

        int u = q.front();
        q.pop();

        for (auto p : adj[u]) {

            int v = p.first;

            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    for (int i = 0; i < n; i++) {

        if (!visited[i]) {
            cout << "Village " << i << " is not connected!\n";
            return false;
        }
    }

    cout << "All villages are connected!\n";
    return true;
}

// Display all possible routes
void displayNetwork(int n, vector<Edge>& edges) {

    int total = 0;

    cout << "\nAll Available Routes:\n";

    for (auto e : edges) {

        cout << e.u << " - " << e.v
             << " : " << e.weight << " km\n";

        total += e.weight;
    }

    cout << "Total length of all routes: "
         << total << " km\n";
}

// Compare both algorithms
void compareAlgorithms(int n, vector<Edge>& edges,
                       vector<vector<pair<int, int>>>& adj) {

    vector<Edge> k = kruskal(n, edges);
    vector<Edge> p = prim(n, adj);

    if (k.size() != n - 1 || p.size() != n - 1)
        return;

    int cost1 = 0, cost2 = 0;

    for (auto e : k)
        cost1 += e.weight;

    for (auto e : p)
        cost2 += e.weight;

    cout << "\nComparison:\n";
    cout << "Kruskal Cost: " << cost1 << " km\n";
    cout << "Prim Cost: " << cost2 << " km\n";

    if (cost1 == cost2)
        cout << "Both algorithms give the same result!\n";
}

// Calculate savings
void calculateSavings(int n, vector<Edge>& edges) {

    int allRoutes = 0;

    for (auto e : edges)
        allRoutes += e.weight;

    vector<Edge> mst = kruskal(n, edges);

    if (mst.size() != n - 1)
        return;

    int minimum = 0;

    for (auto e : mst)
        minimum += e.weight;

    cout << "\nCost Analysis:\n";
    cout << "All routes: " << allRoutes << " km\n";
    cout << "Minimum routes: " << minimum << " km\n";
    cout << "Distance saved: "
         << allRoutes - minimum << " km\n";

    if (allRoutes > 0) {
        float percentage =
            (float)(allRoutes - minimum) / allRoutes * 100;

        cout << "Savings: " << percentage << "%\n";
    }
}

// Main function
int main() {

    int n, e;

    cout << "Enter number of villages: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of villages!\n";
        return 0;
    }

    cout << "Enter number of possible routes: ";
    cin >> e;

    if (e < 0) {
        cout << "Invalid number of routes!\n";
        return 0;
    }

    vector<Edge> edges;
    vector<vector<pair<int, int>>> adj(n);

    cout << "\nEnter routes (village1 village2 length):\n";

    for (int i = 0; i < e; i++) {

        int u, v, w;
        cin >> u >> v >> w;

        if (u < 0 || u >= n || v < 0 || v >= n || w <= 0) {
            cout << "Invalid input! Enter this route again:\n";
            i--;
            continue;
        }

        edges.push_back({u, v, w});

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int choice;

    do {

        cout << "\n===== WATER PIPELINE NETWORK =====\n";
        cout << "1. Display Network\n";
        cout << "2. Check Connectivity\n";
        cout << "3. Run Kruskal Algorithm\n";
        cout << "4. Run Prim Algorithm\n";
        cout << "5. Compare Both Algorithms\n";
        cout << "6. Calculate Savings\n";
        cout << "7. Run All\n";
        cout << "8. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                displayNetwork(n, edges);
                break;

            case 2:
                checkConnectivity(n, adj);
                break;

            case 3:
                kruskal(n, edges);
                break;

            case 4:
                prim(n, adj);
                break;

            case 5:
                compareAlgorithms(n, edges, adj);
                break;

            case 6:
                calculateSavings(n, edges);
                break;

            case 7:
                displayNetwork(n, edges);
                checkConnectivity(n, adj);
                kruskal(n, edges);
                prim(n, adj);
                compareAlgorithms(n, edges, adj);
                calculateSavings(n, edges);
                break;

            case 8:
                cout << "Thank you for using the program!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}
