BFS & DFS Algorithm Comparison in C
---
This repository contains a C program that implements Breadth-First Search (BFS) and Depth-First Search (DFS) using a balanced binary tree.
It allows users to compare traversal order, execution time, and algorithm behavior on arrays of different sizes.

Features
---
Interactive menu to select dataset size (50, 100, 150, or custom up to 500 elements)

Random array generation and AVL tree insertion

BFS and DFS traversal

Execution time measurement

Algorithms Overview
---
Breadth-First Search (BFS)

Traverses the tree level by level

Uses a queue to keep track of nodes

Time Complexity: O(n), where n is the number of nodes

Ideal for finding shortest paths in unweighted graphs

Depth-First Search (DFS)

Traverses the tree deeply along each branch before backtracking

Uses recursion or a stack

Time Complexity: O(n), where n is the number of nodes

Ideal for exploring all possible paths in a graph

Example traversal for both algorithms:

           10
         /    \
        5      15
      /  \    /  \
     2    7  12   20

BFS Order: 10 5 15 2 7 12 20

DFS Order (Preorder): 10 5 2 7 15 12 20

Installation and Usage
---
Clone the repository from GitHub.

Compile the C program.

Run the executable and select an option from the menu.

The program will generate a random array, insert elements into a balanced binary tree, perform BFS and DFS traversals, and print the traversal order with execution times.

Example Output
---
50-element array
BFS: 46 27 70 16 35 61 86 ...
DFS: 46 27 16 9 6 4 1 1 ...
BFS Time: 0.000081 seconds
DFS Time: 0.000059 seconds

Performance Notes
---
DFS tends to be slightly faster than BFS due to recursive traversal and fewer memory allocations compared to BFS’s dynamic queue.

Author
---
Omer Cevher
Email: omerc3v@gmail.com

GitHub: https://github.com/CevherOmer
