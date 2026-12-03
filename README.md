# AI Pathfinding Visualizer

*A potentially unsafe link has been removed*

A pathfinding visualization project built in **C++** using **Raylib** that demonstrates how graph-search algorithms explore a grid to find a route between a start node and an end node.

The project currently implements **Breadth-First Search (BFS)** and **Depth-First Search (DFS)** with visual feedback showing node exploration and path reconstruction.

---

<img width="1591" height="789" alt="Alogrithm" src="https://github.com/user-attachments/assets/e32912c3-91e2-44b1-8813-85046f56b643" />


## Features

- Grid-based pathfinding environment
- Random obstacle generation
- Breadth-First Search (BFS)
- Depth-First Search (DFS)
- Animated path reconstruction
- Path tracing visualization
- Start and end node generation
- Step numbering for visited nodes
- Real-time algorithm visualization
- Built with Raylib

---

## Visualization Legend

| Color | Meaning |
|---------|---------|
| Blue | Start Node |
| Green | End Node |
| Dark Gray | Blocked Node / Obstacle |
| Red | Final Path |
| White | Traversable Node |

---

## Algorithms

### Breadth-First Search (BFS)

Breadth-First Search explores nodes level by level.

Characteristics:

- Complete algorithm
- Guarantees the shortest path in an unweighted grid
- Uses a queue (FIFO)
- Expands evenly from the start node

### Depth-First Search (DFS)

Depth-First Search explores one branch as far as possible before backtracking.

Characteristics:

- Uses a stack (LIFO)
- Does not guarantee the shortest path
- Often explores fewer nodes initially
- Useful for graph traversal and maze solving

---

## How It Works

1. A grid is generated.
2. Random obstacles are placed throughout the board.
3. A random start node is selected.
4. A random end node is selected.
5. The chosen search algorithm explores neighboring nodes.
6. Each visited node records its parent.
7. Once the goal is reached, the path is reconstructed by following parent nodes backward.
8. The final path is animated and highlighted on screen.

---

## Controls

| Action | Description |
|----------|-----------|
| Run Program | Generate a new random pathfinding scenario |
| BFS | Find the shortest route using Breadth-First Search |
| DFS | Find a route using Depth-First Search |

---

## Technical Details

### Grid Representation

The environment is represented as a two-dimensional grid of nodes.

Each node stores:

- Row index
- Column index
- Parent node
- Visit state
- Step count
- Obstacle state
- Visual properties

### Neighbor Detection

Each node evaluates four possible neighbors:

- Up
- Down
- Left
- Right

Diagonal movement is intentionally disabled.

### Path Reconstruction

After reaching the destination node, the algorithm traces backward through each node's parent reference until the starting node is reached.

The resulting path is then reversed and animated from start to finish.

### Time Complexity

| Algorithm | Time Complexity |
|------------|----------------|
| BFS | O(V + E) |
| DFS | O(V + E) |

Where:

- V = Number of vertices (nodes)
- E = Number of edges (connections)

---

## Project Structure

```text
.
├── AiSnake.cpp
├── AiSnake.h
├── Node.h
├── README.md
```

---

## Future Improvements

- A* Pathfinding
- Dijkstra's Algorithm
- Weighted Nodes
- Diagonal Movement
- Interactive Obstacle Placement
- User-defined Start/End Nodes
- Maze Generation
- Adjustable Grid Sizes
- Pathfinding Statistics
- Search Speed Controls

---

## Built With

- C++
- Raylib
- STL Containers
  - Queue
  - Stack
  - Vector

---

## Educational Purpose

This project was created to demonstrate and compare common pathfinding and graph traversal algorithms through interactive visualization. It serves as a learning tool for understanding how BFS and DFS explore a search space and reconstruct paths.

---

## Author

Made by **Divine Manome**
