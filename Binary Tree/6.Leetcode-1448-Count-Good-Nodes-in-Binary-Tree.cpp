// 1448. Count Good Nodes in Binary Tree
https://leetcode.com/problems/count-good-nodes-in-binary-tree/

// Given a binary tree root, a node X in the tree is named good if in the path from root to X
// there are no nodes with a value greater than X.
// Return the number of good nodes in the binary tree.

// Example 1:
// Input: root = [3,1,4,3,null,1,5]
// Output: 4
// Explanation: Root (3) is always good. Node 4 -> (3,4), Node 5 -> (3,4,5), Node 3 -> (3,1,3) are good.

// Example 2:
// Input: root = [3,3,null,4,2]
// Output: 3
// Explanation: Node 2 -> (3,3,2) is not good, because 3 is higher than it.

// Example 3:
// Input: root = [1]
// Output: 1

//solution:
