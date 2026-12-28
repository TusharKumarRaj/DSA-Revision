// Bottom View of Binary Tree
https://practice.geeksforgeeks.org/problems/bottom-view-of-binary-tree/1

// Given a binary tree, return an array where elements represent the bottom view of the binary tree
// from left to right.
// Note: If there are multiple bottom-most nodes for a horizontal distance from the root, then the
// latter one in the level order traversal is considered.

// Example 1:
// Input:
//        1
//      /   \
//     3     2
// Output: [3, 1, 2]

// Example 2:
// Input:
//          10
//        /    \
//       20    30
//      /  \
//     40   60
// Output: [40, 20, 60, 30]

//solution:
//imagine looking at the tree from below. for every vertical column we only see the lowest node.
//to identify columns we give every node a horizontal distance (hd):
//root = 0, going left = hd - 1, going right = hd + 1.
//nodes with the same hd are in the same column.

//Example 2:           10 (0)
//                   /      \
//               20 (-1)    30 (1)
//               /    \
//           40 (-2)  60 (0)
//column -2: 40 | column -1: 20 | column 0: 10, 60 -> 60 is lower | column 1: 30
//answer: 40 20 60 30

//tie rule: if two nodes are in the same column AND at the same depth, the one that comes later
//in level order (more to the right) is taken.

//=====================================================================
//approach 1 (brute force): DFS, store every node in its column
//=====================================================================
//store (depth, value) for every node in its column, then for each column pick the deepest one.
//DFS goes left before right, so nodes on the same level are visited left to right,
//so for the same depth the later visit wins (>= not >).
//map<int, vector<...>> means one key (hd) has one value which is a vector, so a column can hold
//many nodes. cols[hd] creates an empty vector if the key doesn't exist, then push_back adds to it.

class Solution {
  public:
    void dfs(Node* root, int hd, int depth, map<int, vector<pair<int,int>>>& cols)
    {
        if (root == NULL)
            return;

        cols[hd].push_back({depth, root->data});

        dfs(root->left,  hd - 1, depth + 1, cols);
        dfs(root->right, hd + 1, depth + 1, cols);
    }

    vector<int> bottomView(Node *root) {
        vector<int> ans;
        if (!root) return ans;

        map<int, vector<pair<int,int>>> cols;     //hd -> list of (depth, value)
        dfs(root, 0, 0, cols);

        for (auto& [hd, nodes] : cols)            //map is sorted by hd: left to right
        {
            int bestDepth = -1, bestVal = 0;

            for (auto& [depth, val] : nodes)
            {
                if (depth >= bestDepth)           //deeper wins, same depth -> later wins
                {
                    bestDepth = depth;
                    bestVal = val;
                }
            }

            ans.push_back(bestVal);
        }

        return ans;
    }
};

//TC: O(n log n) -> every node inserted in the map + every stored node checked once.
//SC: O(n) -> stores ALL nodes, not just one per column.

//=====================================================================
//approach 2: BFS + map
//=====================================================================
//BFS visits nodes top to bottom and left to right (level order). so if we keep overwriting
//mp[hd], the last node written in each column is the lowest one, and for a tie on the same
//level it's the later one in level order. so no depth checks needed.
//we use map (not unordered_map) because map keeps keys sorted, so iterating it gives the
//columns from left to right directly.

class Solution {
  public:
    vector<int> bottomView(Node *root) {
        vector<int> ans;
        if (!root) return ans;

        map<int, int> mp;                     //hd -> last node seen in that column
        queue<pair<Node*, int>> q;            //(node, its hd)
        q.push({root, 0});

        while (!q.empty())
        {
            auto [node, hd] = q.front();
            q.pop();

            mp[hd] = node->data;              //overwrite: later in level order wins

            if (node->left)  q.push({node->left,  hd - 1});
            if (node->right) q.push({node->right, hd + 1});
        }

        for (auto& [hd, val] : mp)            //sorted by hd: left to right
            ans.push_back(val);

        return ans;
    }
};

//TC: O(n log n) -> every node visited once, map insert is O(log n).
//SC: O(n) -> queue + map.

//=====================================================================
//approach 3 (optimal): DFS with one node per column + unordered_map + minHd
//=====================================================================
//keep only the best (depth, value) per column and overwrite when the new node is at least as
//deep. we need depth here because DFS doesn't go level by level, so "last write wins" alone
//would be wrong.
//mp.count(hd) checks if the column already exists without inserting anything
//(mp[hd] would silently create a default entry).

//unordered_map is not sorted, and hd can be negative, so we can't use hd as a vector index.
//we find the smallest hd (minHd) and shift every key by it: index = hd - minHd.
//this just shifts the origin so the leftmost column becomes index 0:
//hd:    -2  -1   0   1   2
//index:  0   1   2   3   4
//columns are continuous (no gaps), so mp.size() columns fit exactly.

class Solution {
  public:
    void helper(Node* root, int hd, int depth, unordered_map<int, pair<int,int>>& mp)
    {
        if (root == NULL) return;

        if (!mp.count(hd) || depth >= mp[hd].first)   //deeper wins, same depth -> later wins
            mp[hd] = {depth, root->data};

        helper(root->left,  hd - 1, depth + 1, mp);
        helper(root->right, hd + 1, depth + 1, mp);
    }

    vector<int> bottomView(Node *root) {
        if (!root) return {};

        unordered_map<int, pair<int,int>> mp;         //hd -> (depth, value)
        helper(root, 0, 0, mp);

        int minHd = INT_MAX;
        for (auto& [hd, p] : mp)
            minHd = min(minHd, hd);

        vector<int> v(mp.size());
        for (auto& [hd, p] : mp)
            v[hd - minHd] = p.second;                 //shift so leftmost column is index 0

        return v;
    }
};

//TC: O(n) -> every node visited once, unordered_map operations are O(1) on average.
//SC: O(n) -> map (one entry per column) + O(h) recursion stack.

//NOTE: mistakes I made in my first DFS attempt:
//1. didn't track depth, so a shallow node on the right overwrote a deeper node from the left:
//          1
//        /   \
//       2     3        column 1: 8 (depth 3) should win, but DFS visits 3 after 8,
//        \              so 3 overwrote it.
//         5
//          \
//           8
//2. used v[key] directly, but keys can be negative -> out of bounds. fixed with hd - minHd.

//NOTE: "last write" only works with BFS. with DFS, compare depths yourself.
