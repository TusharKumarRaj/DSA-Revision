// 226. Invert Binary Tree
https://leetcode.com/problems/invert-binary-tree/description/

// Given the root of a binary tree, invert the tree, and return its root.

// Example 1:
// Input: root = [4,2,7,1,3,6,9]
// Output: [4,7,2,9,6,3,1]

// Example 2:
// Input: root = [2,1,3]
// Output: [2,3,1]

// Example 3:
// Input: root = []
// Output: []

//solution:

//using DFS, we can go to the left most node first and then
//to the right of it, this way we will be at the 2nd last node
//with say 1 left node and 1 right node, then we do
//Node* temp = root->left;
//and root->left = root->right; root->right = temp;
//this way the whole node will get swapped, so if we are at a higher level, then the lower nodes
//are already reversed with respect to the higher nodes and those higher nodes will get reversed
//wrt the highest node, this way the reversed lower node will go along with the reversed higer node.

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
    TreeNode* invertTree(TreeNode* root) {
        
        if(root == NULL)
         return NULL;
        
        invertTree(root->left);
        invertTree(root->right);

        TreeNode* temp = root->left;
        root->left = root->right;
        root->right = temp;


        return root;
        
    }
};

//TC -> O(n)
//SC -> O(h) , h-> height of the tree

//using BFS, we use a queue and store every node and for every node we swap its left and right

TreeNode* invertTree(TreeNode* root) {
    if(root==NULL)
        return NULL;

    queue<TreeNode*> q;
    q.push(root);

    while(!q.empty())
    {
        TreeNode* node = q.front();
        q.pop();

        swap(node->left, node->right);

        if(node->left!=NULL)
            q.push(node->left);
        if(node->right!=NULL)
            q.push(node->right);
    }
    return root;
}

//TC -> O(n)
//SC -> O(w) w-> width of the tree (widest level).
