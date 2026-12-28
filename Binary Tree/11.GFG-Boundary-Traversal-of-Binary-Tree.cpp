// Boundary Traversal of Binary Tree
https://practice.geeksforgeeks.org/problems/boundary-traversal-of-binary-tree/1

// Given a Binary Tree, find its Boundary Traversal. The traversal should be in the following order:
// 1. Left Boundary: nodes from root going down the left side (prefer left child, else right child),
//    excluding leaf nodes.
// 2. Leaf Nodes: all leaf nodes from left to right.
// 3. Reverse Right Boundary: nodes on the right side going up (prefer right child, else left child),
//    excluding leaf nodes, in reverse order.
// Note: If the root has no left subtree / right subtree, the root itself is the left / right boundary.

// Example 1:
// Input: root = [1, 2, 3, 4, 5, 6, 7, N, N, 8, 9, N, N, N, N]
// Output: [1, 2, 4, 8, 9, 6, 7, 3]

// Example 2:
// Input: root = [1, N, 2, N, 3, N, 4, N, N]
// Output: [1, 4, 3, 2]
// Explanation: Left boundary is just the root (no left subtree), leaf is 4, right boundary reversed is 3, 2.

//solution:
//we need to print the boundary of the tree in anticlockwise order starting from root.
//boundary = root -> left boundary (top to bottom) -> all leaves (left to right)
//           -> right boundary (bottom to top)

//so we break the problem into 3 parts and write a function for each:

//1. left boundary: we start from root->left and keep going down the left edge.
//we always prefer the left child, but if there is no left child we go to the right child,
//because then the right child is the outermost node on the left edge.
//(left boundary doesn't mean only left children, it means the outer edge on the left side)
//we skip leaf nodes here because leaves are added separately in step 2, otherwise they
//would be printed twice.

//2. leaves: we do a DFS (left first, then right) so the leaves come in left to right order,
//and we add a node if it is a leaf.

//3. right boundary: mirror of the left boundary, we start from root->right and prefer the
//right child, if there is no right child we go to the left child. we skip leaves here too.
//but right boundary has to be added bottom to top, so we store it in a temp array first
//and then add it to ans in reverse.

//root is added separately at the start. if root itself is a leaf (tree has only one node),
//we add it once and return, otherwise leafTraversal would add it again.

//Example:          1
//                /   \
//               2     3
//                \   / \
//                 4 5   6
//                / \
//               7   8
//root: 1
//left boundary: 2 (no left child, so go right) -> 4 (go left) -> 7 is a leaf, stop. => 2, 4
//leaves: 7, 8, 5, 6
//right boundary: 3 -> 6 is a leaf, stop. temp = {3}, reversed => 3
//answer: 1 2 4 7 8 5 6 3

//code:
/* Node Structure
class Node {
  public:
    int data;
    Node* left, *right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
    vector<int> ans;

    bool isLeaf(Node* root)
    {
        return (root->left == NULL && root->right == NULL);
    }

    void leftTraversal(Node* root)
    {
        Node* curr = root->left;

        while(curr)
        {
            if(!isLeaf(curr))
             ans.push_back(curr->data);

            if(curr->left)
             curr = curr->left;

            else
             curr = curr->right;
        }
    }

    void leafTraversal(Node* root)
    {
       if(!root)
        return;

       if(isLeaf(root))
        ans.push_back(root->data);

       leafTraversal(root->left);
       leafTraversal(root->right);
    }

    void rightTraversal(Node* root) {

            Node* curr = root->right;
            vector<int> temp;

            while (curr) {

                if (!isLeaf(curr))
                    temp.push_back(curr->data);

                if (curr->right)
                    curr = curr->right;
                else
                    curr = curr->left;
            }

            for (int i = temp.size() - 1; i >= 0; i--)
                ans.push_back(temp[i]);
    }

    vector<int> boundaryTraversal(Node *root) {

        if (!isLeaf(root))
         ans.push_back(root->data);

        else {
         ans.push_back(root->data);
         return ans;
        }

        leftTraversal(root);
        leafTraversal(root);
        rightTraversal(root);

        return ans;
    }
};

//TC: O(n) -> left boundary and right boundary take O(h) each, leaf traversal visits every node once.
//SC: O(h) -> recursion stack for leaf traversal + temp array for right boundary (at most h nodes).
//(ans array of size O(n) is the output, so not counted as extra space)

//NOTE: ans is a member variable, so if boundaryTraversal is called twice on the same object
//it will keep the old answer too. clear it at the start (ans.clear()) to be safe.
//also root == NULL is not handled, GFG guarantees at least one node, but  can add
//if(!root) return {}; to be safe.
