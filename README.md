# DSA Assignment 4 — Hashing, Trees and Graph Algorithms

**Student Name:** Alisha Saher
**Roll Number:** F24-0673
**Section:** A
**Program:** BS Software Engineering
**Department:** Information Technology, The University of Haripur
**Submitted To:** Mr. Shahbaz Ahmed
**Course:** Data Structures and Algorithms (DSA)

## System
Information & Navigation System for Haripur — hashing of 10 real places, a Binary Search Tree, a weighted graph of 7 real locations with Google Maps distances, Dijkstra's shortest path and a topological sort of 6 courses.

## Personalized Parameters (Roll No. F24-0673)
- RR = 73, T = 7, U = 3
- Hash table size: m = 11 + (73 mod 5) = 14
- Hash function: h(key) = (ASCII sum of key + 73) mod 14
- BST keys: key_i = (73 + 13i) mod 100, i = 0..9 → 73, 86, 99, 12, 25, 38, 51, 64, 77, 90
- Graph start vertex: 73 mod 7 = 3 (Sarai Saleh Bazaar)
- Graph destination vertex: (73 + 3) mod 7 = 6 (Tarbela Dam)

## Parts
1. Part 1(a) — Hashing: Separate Chaining (table size 14, 10 places, 2 collisions, load factor 0.71)
2. Part 1(b) — Hashing: Linear Probing (same keys, 5 extra probes)
3. Part 2 — Binary Search Tree (insert 10 keys, traversals, height 5, search 38, delete root 73 → new root 77)
4. Part 3 — Graph: BFS and DFS (7 locations, 12 roads with Google Maps distances, BFS and DFS from vertex 3)
5. Part 4 — Dijkstra's Shortest Path (own array-based binary min-heap; shortest path 3 → 4 → 6, 60 km)
6. Part 5 — Topological Sort (Kahn's algorithm with own array queue; 6 courses; cycle detection)

## Repository Structure
- `Source_Code/Assignment4.cpp` — complete C++ program (menu-driven)
- `Screenshots/` — output screenshots for every part
- `Report/Assignment4_Report.pdf` — full printed report
