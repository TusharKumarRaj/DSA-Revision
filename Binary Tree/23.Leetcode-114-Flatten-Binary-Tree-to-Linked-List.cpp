// 114. Flatten Binary Tree to Linked List
https://leetcode.com/problems/flatten-binary-tree-to-linked-list/

// Given the root of a binary tree, flatten the tree into a "linked list":
// - The "linked list" should use the same TreeNode class where the right child pointer points to the
//   next node in the list and the left child pointer is always null.
// - The "linked list" should be in the same order as a pre-order traversal of the binary tree.
// Follow up: Can you flatten the tree in-place (with O(1) extra space)?

// Example 1:
// Input: root = [1,2,5,3,4,null,6]
// Output: [1,null,2,null,3,null,4,null,5,null,6]

// Example 2:
// Input: root = []
// Output: []

// Example 3:
// Input: root = [0]
// Output: [0]

//solution:
//we need to flatten the tree into a "linked list" using right pointers, in PREORDER order
//(root -> left subtree -> right subtree), and every left pointer must be NULL.

//Example:      1
//             / \
//            2   5
//           / \   \
//          3   4   6
//preorder: 1 2 3 4 5 6
//result: 1 -> 2 -> 3 -> 4 -> 5 -> 6 (all using right pointers)

//=====================================================================
//my first attempt (wrong):
//=====================================================================
//idea: move the left subtree to the right, then attach the old right subtree to the end of it.

class Solution {
public:
    TreeNode* curr;
    void flatten(TreeNode* root) {

        if(root == NULL)
         return;

        if(root->left == NULL && root->right == NULL)
         return;

        TreeNode* right = root->right;

        root->right = root->left;

        curr = root->right;

        flatten(root->left);

        root->left = NULL;

        curr->right = right;

        flatten(curr->right);
    }
};

//why it was wrong:
//1. curr = root->right points to the START of the flattened left part, not its END. so the old
//   right subtree gets attached in the wrong place (right after the first node of the left part,
//   overwriting the rest of it).
//2. if root->left is NULL, then curr becomes NULL and curr->right crashes.

//=====================================================================
//approach 1: my idea fixed (top-down, find the tail)
//=====================================================================
//save both subtrees first, flatten each one separately, put the flattened left part on the right,
//then walk to the END of the list and attach the flattened right part there.
//if left is NULL, tail starts at root and doesn't move, so right is attached directly to root.

class Solution {
public:
    void flatten(TreeNode* root) {

        if(root == NULL)
         return;

        TreeNode* left = root->left;      // save both subtrees first
        TreeNode* right = root->right;

        flatten(left);                    // flatten each one separately
        flatten(right);

        root->left = NULL;
        root->right = left;               // flattened left goes on the right

        TreeNode* tail = root;            // walk to the END of the list
        while(tail->right != NULL)
         tail = tail->right;

        tail->right = right;              // attach the flattened right part there
    }
};

//TC: O(n^2) worst case -> walking to the tail repeats work (e.g. a tree where every node only has
//a left child).
//SC: O(h) -> recursion stack.

//=====================================================================
//approach 2 (optimal): build the list from the back with prev
//=====================================================================
//the final list is in preorder: root -> left -> right.
//if we visit nodes in the REVERSE of that (right, left, root), each node we reach should point to
//the node we visited just before it. so we keep a prev pointer:
//- root->right = prev  (point to the rest of the list, which is already built)
//- root->left = NULL
//- prev = root         (now this node is the start of the list)
//no searching for the end, no special cases.

//dry run on the example (reverse preorder: 6 5 4 3 2 1):
//visit 6: 6->right = NULL, prev = 6           list: 6
//visit 5: 5->right = 6,    prev = 5           list: 5 6
//visit 4: 4->right = 5,    prev = 4           list: 4 5 6
//visit 3: 3->right = 4,    prev = 3           list: 3 4 5 6
//visit 2: 2->right = 3, 2->left = NULL        list: 2 3 4 5 6
//visit 1: 1->right = 2, 1->left = NULL        list: 1 2 3 4 5 6

//why it's safe to change root->right: we call flatten(root->right) and flatten(root->left) BEFORE
//changing root's pointers, so both subtrees are already done when we overwrite them.

//code:
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* prev = NULL;

    void flatten(TreeNode* root) {

        if(root == NULL)
         return;

        flatten(root->right);
        flatten(root->left);

        root->right = prev;
        root->left = NULL;

        prev = root;
    }
};

//TC: O(n) -> every node visited once.
//SC: O(h) -> recursion stack.

//NOTE: same pattern as Binary Tree to DLL and Recover BST:
//"traverse in the order I need (or its reverse), keep prev, link the current node to prev."
//when a problem says "link the nodes in some order", try this first.

//NOTE: my first idea (move left subtree to the right, attach old right to the end of it) is the
//basis of a known O(1) space iterative solution: for each node, find the rightmost node of its
//left subtree, attach root->right there, move left to right, then go right.
