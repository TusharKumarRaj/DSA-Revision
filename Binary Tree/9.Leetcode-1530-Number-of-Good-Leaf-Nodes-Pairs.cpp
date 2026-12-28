// 1530. Number of Good Leaf Nodes Pairs
https://leetcode.com/problems/number-of-good-leaf-nodes-pairs/description/

// You are given the root of a binary tree and an integer distance. A pair of two different leaf nodes
// of a binary tree is said to be good if the length of the shortest path between them is less than
// or equal to distance.
// Return the number of good leaf node pairs in the tree.

// Example 1:
// Input: root = [1,2,3,null,4], distance = 3
// Output: 1
// Explanation: The leaf nodes are 3 and 4, shortest path between them is 3. This is the only good pair.

// Example 2:
// Input: root = [1,2,3,4,5,6,7], distance = 3
// Output: 2
// Explanation: Good pairs are [4,5] and [6,7] with shortest path = 2.

// Example 3:
// Input: root = [7,1,4,6,null,5,3,null,null,null,null,null,2], distance = 3
// Output: 1
// Explanation: The only good pair is [2,5].

//solution:
//this is a kind of problem in which we have to send some information from child to parent.
//this is a pattern in tree problems. Here we need to store distance of leaf nodes maybe in an array

//what we do is if we reach a leaf node, we return {1} otherwise, we call the function for 
//root->left and root->right, this way we will reach leaf nodes of both sides eventually

//but we need to do something after we come back from recursion as well, 
// we traverse through left array and right array and calculate distances ,if they are less than 
//or equal to distance then we increase our count++. We also want to store
//the dist of leaf node wrt to every node and also use the distances of different leaf nodes
//to check if they sum up to <= distance.
//so we create another array and we store all the distances in left array and right array in a single
//array.

//also for a case in which a node has left child but not right child we need one more base case
// if  root == null  return {0}, so we need to make sure we dont use this 0 anywhere to calc
//the distance because the 0 just represents absence here not actual distance.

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
    vector<int> solve(TreeNode* root, int& distance, int& count)
    {
        if(root == NULL)
         return {0}; //we can return {} to avoid !=0 checks.

        if(root->left == NULL && root->right==NULL)
          return {1};


        vector<int> left = solve(root->left,distance,count);
        vector<int> right = solve(root->right,distance,count);

        for(auto& l: left)
        {
            for(auto& r: right)
            {
                if(l!=0 && r!=0 && l+r<=distance)
                 count++;

            }
        }

       vector<int>curr_d;

       for(auto& l: left)
       {
         if(l!=0 && l<distance)
          curr_d.push_back(l+1);
       }

       for(auto& r: right)
       {
         if(r!=0 && r<distance)
          curr_d.push_back(r+1);
       }


       return curr_d;

    }

    int countPairs(TreeNode* root, int distance) {

        int count = 0;

        solve(root,distance,count);


        return count;
        
    }
};

//TC: O(n + L^2), worst case O(n^2), where L = number of leaf nodes.
//    - every node is visited once: O(n)
//    - a pair of leaves is compared only at their LCA, so all comparisons together
//      are at most L*L across the whole tree
//    - a leaf's distance is passed up at most `distance` levels (we drop it after that),
//      so copying values up costs O(L * distance), which is small since distance <= 10
//    - L can be about n/2, so the worst case is O(n^2)

//SC: O(h + L) -> h for the recursion stack, L for the distance arrays alive at any time.

//Optimisation: since distance <= 10, return a frequency array cnt[d] (number of leaves at
//distance d) instead of a list. Then each node does O(distance^2) work:
//TC: O(n * distance^2) ~ O(n), SC: O(h * distance).
