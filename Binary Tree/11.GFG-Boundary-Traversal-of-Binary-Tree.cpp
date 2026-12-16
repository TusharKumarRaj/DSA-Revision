// Boundary Traversal of Binary Tree
https://practice.geeksforgeeks.org/problems/boundary-traversal-of-binary-tree/1

// Given a Binary Tree, find its Boundary Traversal. The traversal should be in the following order:
// 1. Left Boundary: nodes from root going down the left side (prefer left child, else right child),
//    excluding leaf nodes.
// 2. Leaf Nodes: all leaf nodes from left to right.
// 3. Reverse Right Boundary: nodes on the right side going up (prefer right child, else left child),
//    excluding leaf nodes, in reverse order.
// Note: If the root has no left subtree / right subtree, the root itself is the left / right boundary.

// Example 1:
// Input: root = [1, 2, 3, 4, 5, 6, 7, N, N, 8, 9, N, N, N, N]
// Output: [1, 2, 4, 8, 9, 6, 7, 3]

// Example 2:
// Input: root = [1, N, 2, N, 3, N, 4, N, N]
// Output: [1, 4, 3, 2]
// Explanation: Left boundary is just the root (no left subtree), leaf is 4, right boundary reversed is 3, 2.

//solution:
