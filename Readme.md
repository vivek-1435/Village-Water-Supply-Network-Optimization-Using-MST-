# Water Pipeline Network Optimization Using DSA

## 1. Project Overview

The Water Pipeline Network Optimization project is designed to find the shortest possible pipeline network required to connect multiple villages.

Suppose a government wants to supply water to different villages. There are several possible routes between villages, and each route has a different distance.

Building every possible pipeline can be expensive and wasteful.

This project uses **Minimum Spanning Tree (MST)** algorithms to find the minimum total pipeline length while connecting all villages.

The project is implemented using C++ and basic Data Structures and Algorithms.

## 2. Objectives

- Connect all villages using pipelines.
- Find the minimum total pipeline length.
- Avoid unnecessary connections and cycles.
- Check whether all villages are connected.
- Compare Prim's and Kruskal's algorithms.
- Calculate the distance saved by using the optimized network.

## 3. Algorithms Used

### A. Kruskal's Algorithm

Kruskal's algorithm finds the Minimum Spanning Tree by selecting the shortest available routes first.

**Working:**

1. Sort all routes according to their length.
2. Select the route with the smallest length.
3. Check whether adding the route creates a cycle.
4. If no cycle is formed, add the route.
5. Repeat until all villages are connected.

**Data Structure Used:**
- Sorting
- Disjoint Set Union (DSU)
- Parent Array

**Time Complexity:** `O(E log E)`

### B. Prim's Algorithm

Prim's algorithm builds the Minimum Spanning Tree by starting from one village and connecting the nearest unvisited village.

**Working:**

1. Start from village 0.
2. Find the nearest unvisited village.
3. Connect it to the existing network.
4. Update the distances of neighboring villages.
5. Repeat until all villages are connected.

**Data Structure Used:**
- Arrays
- Graph
- Adjacency List

**Time Complexity:** `O(V² + E)` for this simplified implementation.

### C. BFS (Breadth-First Search)

BFS checks whether all villages are connected.

**Working:**

1. Start from village 0.
2. Visit its connected villages.
3. Continue visiting their neighbors.
4. Check whether every village has been visited.

**Time Complexity:** `O(V + E)`

## 4. Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Programming language |
| STL | Built-in data structures |
| Graph | Represents villages and routes |
| BFS | Connectivity checking |
| DSU | Cycle detection |
| MST | Network optimization |

## 5. Project Features

1. **Display Network:** Shows all available pipeline routes.
2. **Check Connectivity:** Checks whether every village can be reached.
3. **Kruskal's Algorithm:** Finds the minimum pipeline network.
4. **Prim's Algorithm:** Finds the minimum pipeline network using another approach.
5. **Compare Algorithms:** Compares the results of both algorithms.
6. **Calculate Savings:** Shows the distance saved after optimization.
7. **Run All:** Executes all major project operations.

## 6. Example Input

Suppose there are four villages and five possible pipeline routes.

```text
Enter number of villages: 4
Enter number of possible routes: 5

0 1 10
0 2 6
0 3 5
1 3 15
2 3 4
```

## 7. Example Output

The minimum spanning tree selects these routes:

| Connection | Distance |
|---|---:|
| Village 2 - Village 3 | 4 km |
| Village 0 - Village 3 | 5 km |
| Village 0 - Village 1 | 10 km |
| **Total** | **19 km** |

The minimum pipeline length required is **19 km**.

## 8. How to Run the Project

### Step 1: Install a C++ Compiler

Install GCC or MinGW, or use a C++ IDE such as VS Code.

### Step 2: Download or Clone the Repository

```bash
git clone <your-repository-url>
```

### Step 3: Open the Project Folder

```bash
cd water-pipeline-network
```

### Step 4: Compile the Code

```bash
g++ main.cpp -o pipeline
```

### Step 5: Run the Program

On macOS/Linux:

```bash
./pipeline
```

On Windows:

```bash
pipeline.exe
```

## 9. Applications in Real Life

This project can be used in:

- Water supply network planning.
- Connecting villages and cities.
- Road network planning.
- Electrical power distribution.
- Internet cable network planning.
- Designing cost-effective transportation networks.

## 10. Advantages

- Reduces unnecessary pipeline construction.
- Finds the minimum total connection length.
- Helps save construction resources.
- Compares two important graph algorithms.
- Demonstrates practical applications of DSA.

## 11. Limitations

- Assumes pipeline routes have fixed distances.
- Does not calculate actual construction or maintenance costs.
- Requires the network to be connected to generate a complete MST.
- Does not consider geographical obstacles or terrain.

## 12. Conclusion

The Water Pipeline Network Optimization project demonstrates how graph algorithms can solve real-world network problems.

By using Kruskal's and Prim's algorithms, the project finds an efficient way to connect all villages with minimum total pipeline length.

It also demonstrates the practical use of BFS, sorting, DSU, graphs, and Minimum Spanning Trees in C++.

---

**Project Name:** Water Pipeline Network Optimization

**Language:** C++

**Core Concepts:** Graphs, BFS, DSU, Prim's Algorithm, Kruskal's Algorithm, Minimum Spanning Tree.
