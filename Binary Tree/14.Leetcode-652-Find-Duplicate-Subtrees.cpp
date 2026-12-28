// 652. Find Duplicate Subtrees
https://leetcode.com/problems/find-duplicate-subtrees/

// Given the root of a binary tree, return all duplicate subtrees.
// For each kind of duplicate subtrees, you only need to return the root node of any one of them.
// Two trees are duplicate if they have the same structure with the same node values.

// Example 1:
// Input: root = [1,2,3,4,null,2,4,null,null,4]
// Output: [[2,4],[4]]

// Example 2:
// Input: root = [2,1,1]
// Output: [[1]]

// Example 3:
// Input: root = [2,2,2,3,null,3,null]
// Output: [[2,3],[3]]

//solution:
//two subtrees are duplicates if they have the same structure and the same values.
//to compare whole subtrees easily, we turn every subtree into a string (serialize it), then
//two subtrees are the same exactly when their strings are the same.

//we build the string in postorder: first get the strings of the left and right subtrees, then
//make this node's string = val + "," + left string + "," + right string.
//NULL is represented by an empty string "".
//every node adds exactly 2 commas, so the structure is encoded without ambiguity:
//    1           1
//   /             \
//  2               2
//"1,2,,,"     vs  "1,,2,,"   -> different strings, so different trees.

//we store every string in an unordered_map with its count.
//if a string has already been seen exactly once (mp[s] == 1), this is its second time, so it's
//a duplicate and we add the root to ans.
//checking == 1 (not >= 1) makes sure a pattern that appears 3+ times is added only once.

//Example 1:           1
//                   /   \
//                  2     3
//                 /     / \
//                4     2   4
//                     /
//                    4
//leaf 4 -> "4,," appears 3 times -> added once (2nd time)
//subtree 2 with left child 4 -> "2,4,,," appears 2 times -> added
//answer: [[4], [2,4]]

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
    string solve(TreeNode* root, vector<TreeNode*>& ans, unordered_map<string,int>& mp)
    {
        if(root == NULL)
         return "";

        string s = to_string(root->val) + "," + solve(root->left,ans,mp) + "," + solve(root->right,ans,mp);

        if(mp[s] == 1)          //second time we see this pattern -> duplicate
         ans.push_back(root);

        mp[s]++;

        return s;
    }

    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {

        vector<TreeNode*> ans;
        unordered_map<string,int> mp;

        solve(root,ans,mp);

        return ans;
    }
};

//TC: O(n^2) worst case -> at every node we build, copy and hash a string as long as its whole
//subtree. total work = sum of all subtree sizes.
//each node is counted once for every ancestor it has (depth + 1 times), so:
//- skewed tree: depths 0,1,2...n-1 -> O(n^2)
//- balanced tree: depths ~log n -> O(n log n)
//SC: O(n^2) worst case -> the strings stored in the map.

//optimised approach (follow up): give every unique subtree an integer ID.
//instead of the full string, describe a subtree by a small triple: (val, left ID, right ID).
//every new triple gets a new ID. two subtrees get the same ID only if they have the same value
//AND their children have the same IDs, so same ID = same full structure.
//the key is always just 3 numbers, no matter how big the subtree is, so each node costs O(1).

//why does it reduce time: in the string version every node COPIES the whole description of the
//subtree below it. in the ID version every node just POINTS to it with one number, because
//that description was already given an ID once, below.
//chain of 1s:  string version keys: "1,,"  "1,,1,,"  "1,,1,,1,," ... (growing)
//              ID version keys:     "1,0,0" "1,0,1"  "1,0,2"   ... (fixed size)

//code:
class Solution {
    unordered_map<string, int> tripletToId;   // "val,leftId,rightId" -> id
    unordered_map<int, int> count;            // id -> how many times seen
    vector<TreeNode*> ans;

    int getId(TreeNode* root) {
        if (!root) return 0;                  // id 0 = null

        string key = to_string(root->val) + "," +
                     to_string(getId(root->left)) + "," +
                     to_string(getId(root->right));

        if (!tripletToId.count(key))
            tripletToId[key] = tripletToId.size() + 1;   // new unique subtree

        int id = tripletToId[key];

        if (++count[id] == 2)                 // second time -> duplicate
            ans.push_back(root);

        return id;
    }

public:
    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        getId(root);
        return ans;
    }
};

//TC: O(n) -> every node visited once, each key is a fixed size.
//SC: O(n) -> one entry per unique subtree.

//NOTE: the string version is the expected answer in most interviews. the ID version is a follow up,
//it's usually enough to explain why the string version is O(n^2) and how IDs fix it.
