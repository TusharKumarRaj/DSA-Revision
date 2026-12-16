// Burning Tree
https://www.geeksforgeeks.org/problems/burning-tree/1

// Given a binary tree and a target node value, determine the minimum time required to burn the entire
// tree if the target node is set on fire. In one second, the fire spreads from a node to its left child,
// right child, and parent.
// Note: The tree contains unique values.

// Example 1:
// Input:
//           1
//         /   \
//       2      3
//     /  \      \
//    4    5      6
//        / \      \
//       7   8      9
//                   \
//                   10
// target = 8
// Output: 7
// Explanation: t=0: 8, t=1: 5, t=2: 2,7, t=3: 1,4, t=4: 3, t=5: 6, t=6: 9, t=7: 10

// Example 2:
// Input:
//           1
//         /   \
//       2      3
//     /  \      \
//    4    5      7
//   /    /
//  8    10
// target = 10
// Output: 5

//solution:
