// 1373. Maximum Sum BST in Binary Tree
https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/

// Given a binary tree root, return the maximum sum of all keys of any sub-tree which is also a
// Binary Search Tree (BST).
// Assume a BST is defined as follows:
// - The left subtree of a node contains only nodes with keys less than the node's key.
// - The right subtree of a node contains only nodes with keys greater than the node's key.
// - Both the left and right subtrees must also be binary search trees.

// Example 1:
// Input: root = [1,4,3,2,4,2,5,null,null,null,null,null,null,4,6]
// Output: 20
// Explanation: Maximum sum in a valid BST is obtained in the subtree rooted at node with key = 3.

// Example 2:
// Input: root = [4,3,null,1,2]
// Output: 2
// Explanation: Maximum sum in a valid BST is obtained in the single node with key = 2.

// Example 3:
// Input: root = [-4,-2,-5]
// Output: 0
// Explanation: All values are negatives. Return an empty BST.

//solution:
//we need the max sum among all subtrees that are BSTs.
//to know if a subtree is a BST, every node must be within limits set by its ancestors,
//not just compared with its children.

//approach 1 (my first solution, brute force):
//for every node, check if the subtree starting at it is a BST (checkBST, which passes a range
//down), and if yes, calculate its sum (calcSum), and update maxSum. then do the same for
//root->left and root->right.

//mistakes I made in this version:
//1. the condition in checkBST was inverted: I returned true when the value was in range.
//   it should return false when the value is outside the range:
//   if(root->val >= maxVal || root->val <= minVal) return false;
//2. maxSum started at INT_MIN. but an empty tree counts as a BST with sum 0, so if all BSTs
//   have negative sums, the answer should be 0 (example 3). so maxSum must start at 0.
//3. calcSum updated sum by reference in a confusing way. just return the sum instead.

//code (fixed):
class Solution {
public:
    int maxSum = 0;

    bool checkBST(TreeNode* root, int maxVal, int minVal)
    {
        if(root == NULL)
         return true;

        if(root->val >= maxVal || root->val <= minVal)
         return false;

        return checkBST(root->left, root->val, minVal) &&
               checkBST(root->right, maxVal, root->val);
    }

    int calcSum(TreeNode* root)
    {
        if(root == NULL)
         return 0;

        return root->val + calcSum(root->left) + calcSum(root->right);
    }

    int maxSumBST(TreeNode* root) {

        if(root == NULL)
         return 0;

        if(checkBST(root, INT_MAX, INT_MIN))
            maxSum = max(maxSum, calcSum(root));

        maxSumBST(root->left);
        maxSumBST(root->right);

        return maxSum;
    }
};

//TC: O(n^2) -> at every node we run a full BST check and a full sum of its subtree.
//(n can be 40000, so this can get TLE on a skewed tree.)
//SC: O(h) -> recursion stack.

//NOTE: this can't be made fast with "pass info down" alone. the question "is the subtree rooted
//here a BST and what's its sum" depends on the nodes BELOW, but info passed down only tells a node
//about its ANCESTORS. so each node has to start a new pass down check -> O(n^2).

//approach 2 (optimised): send info UP from children to parent
//to decide if the subtree at a node is a BST, the node needs 4 things from each child subtree:
//1. is it a BST?
//2. its smallest value (right subtree's min must be > node)
//3. its largest value (left subtree's max must be < node)
//4. its sum (to add up)
//so each call returns all 4 together in a struct:
//struct Info { bool isBST; int minVal; int maxVal; int sum; };
//(a struct is a small box holding several values. L.isBST means "is the left subtree a BST?",
//same as .first / .second in a pair but with names.)

//at each node, after getting L and R from the children:
//- this subtree is a BST if: L.isBST && R.isBST && L.maxVal < node->val && node->val < R.minVal
//- if yes: sum = L.sum + R.sum + node->val, update maxSum, return the new min, max and sum
//- if no: return isBST = false (the other values don't matter, the parent will fail too)

//how the values get set: Info L = solve(node->left) copies whatever the child returned in its own
//return {...} line. the first value in each {...} is isBST.
//dry run:     2
//            / \
//           1   3
//solve(1): children NULL -> passes check -> returns {true, 1, 1, 1}
//solve(3): same -> returns {true, 3, 3, 3}
//solve(2): L = {true,1,1,1}, R = {true,3,3,3} -> true && true && 1 < 2 && 2 < 3
//          -> returns {true, 1, 3, 6}

//what NULL returns (the tricky part):
//sum = 0 and isBST = true (empty tree is a BST).
//but min and max can't be 0. leaf -5: left is NULL with max 0 -> check 0 < -5 fails -> wrong.
//NULL must never block the parent's check:
//- L.maxVal < node->val must always be true -> NULL's max = INT_MIN (smaller than everything)
//- node->val < R.minVal must always be true -> NULL's min = INT_MAX (bigger than everything)
//so NULL returns {true, INT_MAX, INT_MIN, 0}. looks backwards but it's on purpose.

//why min(node->val, L.minVal) and max(node->val, R.maxVal) when returning:
//they must be updated, otherwise the parent gets the wrong values:
//     10
//    /
//   5
//    \
//    12
//at 5 the subtree is a BST, but its real max is 12. if 5 returned max = 5, then 10 would check
//5 < 10 and wrongly pass. with max = 12, 12 < 10 fails -> correct.
//and if the left child exists, L.minVal is already the smallest, the min() is only for when the
//left child is NULL: L.minVal = INT_MAX, so min(node->val, INT_MAX) = node->val. same for max.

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
    struct Info {
        bool isBST;
        int minVal;
        int maxVal;
        int sum;
    };

    int maxSum = 0;

    Info solve(TreeNode* node)
    {
        if (node == NULL)
            return {true, INT_MAX, INT_MIN, 0};

        Info L = solve(node->left);
        Info R = solve(node->right);

        if (L.isBST && R.isBST && L.maxVal < node->val && node->val < R.minVal)
        {
            int sum = L.sum + R.sum + node->val;
            maxSum = max(maxSum, sum);

            return {true,
                    min(node->val, L.minVal),
                    max(node->val, R.maxVal),
                    sum};
        }

        return {false, 0, 0, 0};    // not a BST: other values don't matter
    }

    int maxSumBST(TreeNode* root) {
        solve(root);
        return maxSum;
    }
};

//TC: O(n) -> every node visited once.
//SC: O(h) -> recursion stack.

//NOTE: the two tree patterns:
//1. pass info DOWN (parameters) -> when a node's answer depends on its ANCESTORS
//   (Count Good Nodes, Validate BST)
//2. send info UP (return value) -> when a node's answer depends on its DESCENDANTS
//   (Sum Tree, Max Sum BST, LCA)
//sending info up is usually the optimisation of the brute force that calls a helper on every
//subtree (O(n^2) -> O(n)). pass down is already O(n) on its own.
