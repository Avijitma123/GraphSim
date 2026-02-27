# 🚀 GraphSim — Interactive Graph Algorithm Visualizer

An interactive, real-time graph algorithm visualization engine built using **C++17**, **OpenGL**, **GLFW**, and **Dear ImGui**.

GraphSim provides animated step-by-step visualization of classical graph algorithms with dynamic edge highlighting, distance coloring, and priority queue simulation.

---

## ✨ Features

### 🔎 Traversal Algorithms
- Breadth First Search (BFS)
- Depth First Search (DFS)

### 🛣 Shortest Path Algorithms
- Dijkstra (with priority queue visualization)
- Bellman-Ford

### 🌳 Minimum Spanning Tree
- Prim’s Algorithm
- Kruskal’s Algorithm

### 🧠 DAG Algorithm
- Topological Sort

---

## 🎥 Visualization Features

- Real-time animation timeline engine
- Smooth color transitions
- Distance-based gradient coloring
- Relax edge highlighting (temporary)
- Permanent shortest path highlighting
- MST edge highlighting
- Priority Queue live visual panel (Min-Heap view)
- Playback speed control
- Interactive algorithm selection UI

---

## 🏗 Architecture Overview

```
GraphSim/
│
├── core/
│   ├── Graph.hpp / Graph.cpp
│   ├── Step.hpp
│   └── AlgorithmType.hpp
│
├── algorithms/
│   ├── BFS.hpp / BFS.cpp
│   ├── DFS.hpp / DFS.cpp
│   ├── Dijkstra.hpp / Dijkstra.cpp
│   ├── BellmanFord.hpp / BellmanFord.cpp
│   ├── Prim.hpp / Prim.cpp
│   ├── Kruskal.hpp / Kruskal.cpp
│   ├── TopologicalSort.hpp / TopologicalSort.cpp
│   └── AlgorithmFactory.hpp / AlgorithmFactory.cpp
│
├── animation/
│   └── AnimationEngine.hpp / AnimationEngine.cpp
│
├── rendering/
│   ├── Renderer.hpp / Renderer.cpp
│   └── Shader.hpp / Shader.cpp
│
├── ui/
│   └── UILayer.hpp / UILayer.cpp
│
├── app/
│   └── Application.hpp / Application.cpp
│
└── main.cpp
```

### 📌 Module Description

- **core/** → Graph representation and common structures  
- **algorithms/** → All graph algorithm implementations  
- **animation/** → Timeline-based animation engine  
- **rendering/** → OpenGL rendering and shader logic  
- **ui/** → Dear ImGui interface layer  
- **app/** → Application lifecycle and state management  
- **main.cpp** → Program entry point  


## 🖥 Tech Stack

- **C++17**
- **OpenGL 3.3 Core**
- **GLFW**
- **GLAD**
- **Dear ImGui**
- **CMake**

---


---



## 📦 Build & Run (Linux)

```bash
git clone https://github.com/Avijitma123/GraphSim.git
cd GraphSim
mkdir build
cd build
cmake ..
make -j
./GraphSim
