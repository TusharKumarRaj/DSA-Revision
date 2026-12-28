// 429. N-ary Tree Level Order Traversal
https://leetcode.com/problems/n-ary-tree-level-order-traversal/

// Given an n-ary tree, return the level order traversal of its nodes' values.
// Nary-Tree input serialization is represented in their level order traversal, each group of
// children is separated by the null value.

// Example 1:
// Input: root = [1,null,3,2,4,null,5,6]
// Output: [[1],[3,2,4],[5,6]]

// Example 2:
// Input: root = [1,null,2,3,4,5,null,null,6,7,null,8,null,9,10,null,null,11,null,12,null,13,null,null,14]
// Output: [[1],[2,3,4,5],[6,7,8,9,10],[11,12,13],[14]]

/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;
};
*/

//solution:
//same as binary tree level order traversal (LC 102), the only difference is that a node can have
//any number of children instead of just left and right, so we push all of them into the queue.

//we use BFS with a queue. to separate the levels, at the start of each level we store
//size = q.size(). at that moment the queue holds exactly the nodes of the current level, so we
//pop exactly size nodes. the children pushed during this loop belong to the next level and
//wait in the queue for the next round.

//Example 1:          1
//                 /  |  \
//                3   2   4
//               / \
//              5   6
//queue: [1]        -> size 1 -> level [1], push 3, 2, 4
//queue: [3, 2, 4]  -> size 3 -> level [3, 2, 4], push 5, 6 (children of 3)
//queue: [5, 6]     -> size 2 -> level [5, 6], no children
//answer: [[1], [3,2,4], [5,6]]

//code:
/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}

    Node(int _val) {
        val = _val;
    }

    Node(int _val, vector<Node*> _children) {
        val = _val;
        children = _children;
    }
};
*/

class Solution {
public:
    vector<vector<int>> levelOrder(Node* root) {

        vector<vector<int>> ans;

        if(!root) return ans;

        queue<Node*> q;
        q.push(root);

        while(!q.empty())
        {
            int size = q.size();          //number of nodes on this level

            vector<int> nodes;

            for(int i = 0; i < size; i++)
            {
                auto node = q.front();
                q.pop();

                nodes.push_back(node->val);

                for(Node* child : node->children)   //push all children (next level)
                    q.push(child);
            }

            ans.push_back(nodes);
        }

        return ans;
    }
};

//TC: O(n) -> every node is pushed and popped once.
//SC: O(n) -> the queue can hold up to one full level of nodes.

//NOTE: in my first version I used i for both the outer and the inner loop. it works because the
//inner i is a new variable inside the inner loop, but it's confusing to read, so I used a
//range-based loop (for(Node* child : node->children)) for the children instead.
