# Graph Pathfinder

A C++17 graph traversal and shortest-path CLI project implementing BFS and Dijkstra's algorithm on a weighted adjacency list.

## Features

- Directed and undirected weighted edge support
- Breadth-First Search (BFS) traversal order
- Dijkstra's algorithm for shortest paths and total cost with path reconstruction
- Guards against negative edge weights and missing/disconnected nodes

## Project Structure

```text
Graph-Pathfinder/
├── code/
│   └── Graph_Pathfinder.cpp
├── .gitignore
└── README.md
```

## Build & Run

```bash
g++ -std=c++17 -O2 src/Graph_Pathfinder.cpp -o graph_pathfinder
./graph_pathfinder
```
