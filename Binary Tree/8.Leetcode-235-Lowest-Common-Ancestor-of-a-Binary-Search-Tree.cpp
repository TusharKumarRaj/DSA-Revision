// 235. Lowest Common Ancestor of a Binary Search Tree
https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/description/

// Given a binary search tree (BST), find the lowest common ancestor (LCA) node of two given nodes in the BST.
// The lowest common ancestor is defined between two nodes p and q as the lowest node in T that has
// both p and q as descendants (where we allow a node to be a descendant of itself).

// Example 1:
// Input: root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 8
// Output: 6

// Example 2:
// Input: root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 4
// Output: 2
// Explanation: a node can be a descendant of itself.

// Example 3:
// Input: root = [2,1], p = 2, q = 1
// Output: 2

//solution:
//approach 1 (works for any binary tree, not just BST):
//we use DFS and explore both left and right.
//- if root is NULL, return NULL.
//- if root is p or q, return root right away. no need to go deeper: if the other node is below
//  it, then root is the LCA anyway.
//- ask both children. each side tells us whether it found something or not:
//  both non NULL -> p on one side, q on the other -> root is the LCA
//  only one non NULL -> return that non NULL value as it is (it could be p, q, or the LCA found deeper)
//  both NULL -> return NULL

//Example 2:           6
//                   /   \
//                  2     8
//                 / \   / \
//                0   4 7   9
//                   / \
//                  3   5
//p = 2, q = 4: at 6, left returns 2 (2 == p, we stop there), right returns NULL
//-> answer 2. it doesn't matter that we never went below 2 to find 4.

//code:
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {

        if(root == NULL || root == p || root == q)
         return root;

        TreeNode* left = lowestCommonAncestor(root->left,p,q);
        TreeNode* right = lowestCommonAncestor(root->right,p,q);

        if(left == NULL)
         return right;

        else if(right == NULL)
         return left;

        else
         return root;
    }
};

//TC: O(n) -> we visit every node in the worst case.
//SC: O(h) -> recursion stack.
//NOTE: this assumes both p and q exist in the tree. if only one exists, it returns that node.

//approach 2 (using BST property):
//in a BST, left is smaller than root and right is greater than root.
//- if both p and q are smaller than root -> both are in the left subtree -> go left
//- if both are greater than root -> go right
//- anything else -> root is the LCA. this includes:
//  p and q on different sides (split), or root is p or q itself.
//so we don't need to write those cases separately, we just use else.

//mistakes I made:
//1. I compared pointers (root > p) instead of values (root->val > p->val). pointers are memory
//   addresses, comparing them has nothing to do with BST order.
//2. I wrote long conditions for the split case and then didn't know what to return at the end.
//   better way: first handle the cases where we move on (go left, go right), whatever is left
//   is the answer case. the last return should mean something, not just satisfy the compiler.

//code (recursive):
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (root == NULL) return NULL;

        // both smaller -> answer is in the left subtree
        if (p->val < root->val && q->val < root->val)
            return lowestCommonAncestor(root->left, p, q);

        // both bigger -> answer is in the right subtree
        if (p->val > root->val && q->val > root->val)
            return lowestCommonAncestor(root->right, p, q);

        // split, or root is p or q -> root is the LCA
        return root;
    }
};

//TC: O(h) -> we go down only one path, never both sides.
//(O(log n) for a balanced tree, O(n) for a skewed tree.)
//SC: O(h) -> recursion stack.

//approach 3 (iterative):
//we only ever go down one path, so we don't need recursion or any container. just move root.
//(i first wrote this with a queue and called it BFS, but it isn't BFS. BFS explores all nodes at
//a level before going deeper, so the queue holds many nodes. here we push only one child each
//time, so the queue never has more than 1 node. a queue with only one node is just a variable.
//it's a single path walk, like binary search: too big -> go left, too small -> go right,
//otherwise found.)

//code:
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        while (root) {
            if (p->val < root->val && q->val < root->val)
                root = root->left;
            else if (p->val > root->val && q->val > root->val)
                root = root->right;
            else
                return root;   // split, or root is p/q
        }
        return NULL;
    }
};

//TC: O(h)
//SC: O(1) -> no recursion, no extra storage.

//NOTE: while(root) vs while(true): both work here because p and q are guaranteed to exist, so we
//always return before root becomes NULL. but if a node might not exist, while(true) would
//dereference NULL and crash, so while(root) is the safer habit.

//summary:
//| approach           | TC   | SC   |
//| general tree DFS   | O(n) | O(h) |
//| BST recursive      | O(h) | O(h) |
//| BST iterative      | O(h) | O(1) |
