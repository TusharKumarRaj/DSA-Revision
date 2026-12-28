// 222. Count Complete Tree Nodes
https://leetcode.com/problems/count-complete-tree-nodes/

// Given the root of a complete binary tree, return the number of the nodes in the tree.
// In a complete binary tree, every level, except possibly the last, is completely filled, and all
// nodes in the last level are as far left as possible. It can have between 1 and 2^h nodes inclusive
// at the last level h.
// Design an algorithm that runs in less than O(n) time complexity.

// Example 1:
// Input: root = [1,2,3,4,5,6]
// Output: 6

// Example 2:
// Input: root = []
// Output: 0

// Example 3:
// Input: root = [1]
// Output: 1

//solution:
//simple way: count every node with 1 + countNodes(left) + countNodes(right). this works for any
//tree but takes O(n). since the tree is complete, we can do better.

//observation: a perfect binary tree (every level full) of height h has
//1 + 2 + 4 + ... + 2^(h-1) = 2^h - 1 nodes, so we can count it without visiting its nodes.

//how do we know if a subtree is perfect? we go all the way left from the node and count the
//height, and go all the way right and count the height. in a complete tree, if both heights
//are equal then the last level is full, so the subtree is perfect -> return 2^h - 1.

//if the heights are not equal, the subtree is not perfect, so we count it normally:
//1 + countNodes(root->left) + countNodes(root->right).
//the +1 is for the current node itself, because left and right calls only count their subtrees.

//the trick: in a complete tree, at every node at least one of the two subtrees is perfect,
//so one of the two recursive calls returns immediately. this is why it's fast.

//(1 << h) - 1 means 2^h - 1. the brackets are important because - has higher precedence
//than <<, so 1 << h - 1 would be parsed as 1 << (h-1) = 2^(h-1), which is wrong.

//mistake I made: I measured the heights from root->left and root->right instead of root.
//leftCount counts the starting node, so starting from the children gives height - 1, which
//drops a whole level. single node -> heights 0 and 0 -> returns 2^0 - 1 = 0 instead of 1.
//so either measure from root, or use (1 << (left + 1)) - 1.

//Example:        1
//              /   \
//             2     3
//            / \   /
//           4   5 6
//at 1: left height = 3 (1,2,4), right height = 2 (1,3) -> not equal
//  -> 1 + countNodes(2) + countNodes(3)
//at 2: left height = 2, right height = 2 -> perfect -> (1 << 2) - 1 = 3
//at 3: left height = 2 (3,6), right height = 1 (3) -> not equal
//  -> 1 + countNodes(6) + countNodes(NULL)
//  at 6: heights 1 and 1 -> (1 << 1) - 1 = 1, NULL -> 0 -> countNodes(3) = 1 + 1 + 0 = 2
//answer: 1 + 3 + 2 = 6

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
    int leftCount(TreeNode* root)
    {
        int height = 0;

        while(root)
        {
            height++;
            root = root->left;
        }

        return height;
    }

    int rightCount(TreeNode* root)
    {
        int height = 0;

        while(root)
        {
            height++;
            root = root->right;
        }

        return height;
    }

    int countNodes(TreeNode* root) {

        if(root == NULL)
         return 0;

        int left = leftCount(root);     //measure from root itself, not from children
        int right = rightCount(root);

        if(left == right)
         return (1 << left) - 1;        //perfect tree: 2^h - 1 (2^0 + 2^1 + 2^2 ...)

        return 1 + countNodes(root->left) + countNodes(root->right);
    }
};

//TC: O(log^2 n) -> at every level only one recursive call goes deeper (the other subtree is
//perfect and returns right away), so there are O(log n) calls, and each call measures heights
//in O(log n).
//SC: O(log n) -> recursion stack, the height of a complete tree is log n.
