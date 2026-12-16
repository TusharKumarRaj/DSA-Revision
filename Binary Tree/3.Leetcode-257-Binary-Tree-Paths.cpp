// 257. Binary Tree Paths
https://leetcode.com/problems/binary-tree-paths/description/

// Given the root of a binary tree, return all root-to-leaf paths in any order.
// A leaf is a node with no children.

// Example 1:
// Input: root = [1,2,3,null,5]
// Output: ["1->2->5","1->3"]

// Example 2:
// Input: root = [1]
// Output: ["1"]

//solution:
//Simple solution was to create these paths using DFS, most tricky part was the base cases
//initially I added answer to my ans array when root == NULL but thats wrong, because we
//might go left of a tree and get NULL but the last node had a right too, we will count the only
//left part as a path which isnt correct.

// example -> in example 1 we have       1
//                                      / \
//                                      2  3
//                                       \ 
//                                        5 <-- here we go to left of 2 and reach NULL and 
//                                        add "1->2" as an answer 
//so what we do instead is we simply return when root==NULL and 
//we add one more base case of if(root->left == NULL && root->right == NULL), in this case
// we add the answer string to answer array.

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
    vector<string> ans;

    void createPaths(TreeNode* root, string curr)
    {
        if(root==NULL)
         return;

         curr += to_string(root->val);
        

        if(root->left == NULL && root->right == NULL)
        {
            ans.push_back(curr);
            return;

        }

        curr+="->";

       

        createPaths(root->left,curr);
        createPaths(root->right, curr);

    }

    vector<string> binaryTreePaths(TreeNode* root) {

        string curr = "";

        createPaths(root,curr);


        return ans;
        
    }
};

//TC-> O(n*h) because we are passing by value so copy of curr is created for every call 
//SC ->O(h^2) {recursion stack and the string formation}


//if we pass curr by reference, TC -> O(n + L*h), where L is number of leaves, because we still
//copy to curr so that takes time. L*h because we create for each leaf and worst case height is h

//code:
class Solution {
public:
    vector<string> ans;

    void createPaths(TreeNode* root, string& curr)
    {
        if(root==NULL)
         return;

        int len = curr.size();   // remember the old length

        curr+=to_string(root->val);

        if(root->left == NULL && root->right == NULL)
        {
            ans.push_back(curr);
            curr.resize(len);    // resize sets curr's length to len. since we are returning
                                // after this, we need to reset curr before returning.
            return;
        }

        curr+="->";

        createPaths(root->left,curr);
        createPaths(root->right,curr);

        curr.resize(len);        // resize sets curr's length to len
    }

    vector<string> binaryTreePaths(TreeNode* root) {

        string curr = "";

        createPaths(root,curr);

        return ans;
    }
};
