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
//a tree is a sum tree only if EVERY node follows the rule, not just the root.
//so for each node we need two things: the sum of its left subtree + right subtree, and whether
//its left and right subtrees are sum trees themselves.
//base cases: empty tree (NULL) is a sum tree, and a leaf is also a sum tree.

//approach 1 (my first solution):
//write a sumFinder function that returns the sum of all nodes in a subtree.
//in isSumTree, check node->data == sumFinder(left) + sumFinder(right), and also call isSumTree on
//left and right, because the children have to be sum trees too.

//mistake I made: at first I only checked the root and returned true if the root matched.
//it failed for this case:     8
//                            /
//                           3
//                          /
//                         5
//root: 8 == 3 + 5 so it returned true, but node 3 has child 5 and 3 != 5, so it's not a sum tree.
//fixed it by also checking isSumTree(node->left) && isSumTree(node->right).

//code:
/* Definition for Node
class Node {
public:
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};
*/

class Solution {
  public:
    int sumFinder(Node* node)
    {
        if(node == NULL)
         return 0;

        int sum = node->data + sumFinder(node->left) + sumFinder(node->right);

        return sum;
    }

    bool isSumTree(Node* node) {

        if(node == NULL)
         return true;

        if(node->right == NULL && node->left == NULL)
         return true;

        bool left = isSumTree(node->left);
        bool right = isSumTree(node->right);

        bool curr = false;

        if(node->data == sumFinder(node->left) + sumFinder(node->right))
          curr = true;

        return curr && left && right;
    }
};

//TC: O(n^2) -> at every node, sumFinder walks the whole subtree again.
//(O(n log n) for a balanced tree, O(n^2) for a skewed tree.)
//SC: O(h) -> recursion stack.

//approach 2 (optimised):
//the slow part is sumFinder walking the same nodes again and again.
//instead, make one function do both jobs: return the sum of the subtree if it's a sum tree,
//otherwise return -1. so -1 means false, and any other number means true + that's the sum.
//(-1 works because node values are positive, so a real sum can never be -1.)

//at each node:
//- if left or right returned -1 -> that subtree isn't a sum tree -> return -1
//- if node->data != l + r -> this node breaks the rule -> return -1
//- otherwise valid -> return node->data + l + r (the whole subtree's sum) to the parent

//dry run for 8 3 N 5:
//check(5) -> leaf -> 5
//check(3) -> l = 5, r = 0, 3 != 5 -> -1
//check(8) -> l = -1 -> -1
//isSumTree -> false

//code:
class Solution {
  public:
    // returns the sum of this subtree if it's a valid sum tree, otherwise -1
    int check(Node* node)
    {
        if (node == NULL)
            return 0;                       // empty tree: sum is 0, and it's valid

        if (node->left == NULL && node->right == NULL)
            return node->data;              // leaf: always valid, sum = its own value

        int l = check(node->left);
        int r = check(node->right);

        if (l == -1 || r == -1)             // a child subtree isn't a sum tree
            return -1;

        if (node->data != l + r)            // this node breaks the rule
            return -1;

        return node->data + l + r;          // valid: send the whole subtree's sum up
    }

    bool isSumTree(Node* node) {
        return check(node) != -1;
    }
};

//TC: O(n) -> every node is visited once, no separate sum calculation.
//SC: O(h) -> recursion stack.

//NOTE: the same thing can be written with pair<bool,int> instead of -1:
//first = is it a sum tree, second = its sum. this works even if node values could be negative.
class Solution {
  public:
    pair<bool,int> solve(Node* root){
        if(!root)
            return {true, 0};

        if(!root->left && !root->right)
            return {true, root->data};

        auto L = solve(root->left);
        auto R = solve(root->right);

        if(L.first && R.first && (L.second + R.second == root->data))
            return {true, L.second + R.second + root->data};

        return {false, 0};
    }

    bool isSumTree(Node* root) {
        return solve(root).first;
    }
};

//same TC: O(n) and SC: O(h).

//pattern: when a recursive function needs to return "is it valid?" + "some value", either
//use a pair or use an impossible value like -1 to mean invalid. (same idea in LC 110 Balanced
//Binary Tree: return height, or -1 if not balanced.)
