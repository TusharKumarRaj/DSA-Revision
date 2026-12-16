// Sum Tree
https://practice.geeksforgeeks.org/problems/sum-tree/1

// Given a Binary Tree, check whether it is a Sum Tree or not.
// A Binary Tree is a Sum Tree in which the value of each node x is equal to the sum of the nodes
// present in its left subtree and right subtree. An empty tree is also a Sum Tree as the sum of an
// empty tree can be considered to be 0. A leaf node is also considered a Sum Tree.

// Example 1:
// Input:
//     3
//   /   \
//  1     2
// Output: true
// Explanation: The sum of left subtree and right subtree is 1 + 2 = 3, which is the value of the root.

// Example 2:
// Input:
//           10
//         /    \
//       20      30
//     /   \
//    10    10
// Output: false
// Explanation: The given tree is not a sum tree. For the root node, sum of elements in left subtree
// is 40 and sum of elements in right subtree is 30. Root element = 10 which is not equal to 30+40.

//solution:
