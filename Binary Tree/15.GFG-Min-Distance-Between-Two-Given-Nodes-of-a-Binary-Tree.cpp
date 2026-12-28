// Min distance between two given nodes of a Binary Tree
https://practice.geeksforgeeks.org/problems/min-distance-between-two-given-nodes-of-a-binary-tree/1

// Given a binary tree with n nodes and two node values, a and b, find the minimum distance between them.
// The given values a and b will always be present in the tree and will be distinct.

// Example 1:
// Input:
//         1
//       /  \
//      2    3
// a = 2, b = 3
// Output: 2
// Explanation: 2 -> 1 -> 3, the minimum distance is 2.

// Example 2:
// Input:
//         11
//       /   \
//      22    33
//     /  \  /  \
//    44  55 66  77
// a = 77, b = 22
// Output: 3
// Explanation: 77 -> 33 -> 11 -> 22, the minimum distance is 3.

//solution:
//first idea: find the distance of a from the root and the distance of b from the root, then add.
//this works only when the path from a to b goes through the root (a and b on opposite sides).
//if both are on the same side, the path from root down to where they split gets counted twice.

//Example:      1
//             / \
//            2   3        a = 4, b = 5
//           / \
//          4   5
//dist(4) = 2, dist(5) = 2, so 2 + 2 = 4, but the real answer is 2 (4 -> 2 -> 5).
//the shared part 1 -> 2 is counted in both distances.

//(another idea I tried: -1 for left, +1 for right. this doesn't work because it gives the
//column of a node, not the distance. two nodes can be in the same column and still be far apart.)

//so where do the paths of a and b split? at the highest node on the path between a and b,
//which is the LCA (lowest common ancestor).
//distance(a, b) = dist(root, a) + dist(root, b) - 2 * dist(root, LCA)
//(subtract twice because the shared part is counted in both distances)
//simpler: measure from the LCA instead of the root, then nothing is counted twice:
//distance(a, b) = dist(LCA, a) + dist(LCA, b)

//LCA:
//- if root is NULL return NULL
//- if root is a or b, return root right away (no need to go deeper, if the other node is below
//  it, then root is the LCA anyway)
//- ask both children. each side only tells us whether it found something or not:
//  both non NULL -> a on one side, b on the other -> root is the LCA
//  only one non NULL -> return that non NULL value as it is (it could be a, b, or the LCA found deeper)
//  both NULL -> return NULL (covered by "return right", since right is NULL then)

//mistakes I made in LCA: I checked left->data == a / b after the recursion.
//1. a side can also return the LCA found deeper, which is neither a nor b, so those checks failed.
//2. left->data / right->data crashed when that side was NULL.
//3. after adding NULL checks, the case "left found, right NULL" fell through to return root.
//all of these go away by only checking whether each side is NULL or not, not what value it is.

//dist(root, target): number of edges from root down to target, or -1 if target isn't below root.
//we can't just keep going left or keep going right, because the path to a node can zigzag
//(left then right), so we search both sides like in LCA.
//- root NULL -> -1
//- root is target -> 0
//- if found in left -> left + 1 (one more edge to reach root)
//- if found in right -> right + 1
//- otherwise -> -1

//code:
/* A binary tree node
class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};
 */

class Solution {
  public:
    Node* LCA(Node* root, int a, int b)
    {
        if(root == NULL)
         return NULL;

        if(root->data == a || root->data == b)
         return root;

        Node* left = LCA(root->left, a , b);
        Node* right = LCA(root->right, a , b);

        if(left != NULL && right != NULL)    //a on one side, b on the other
         return root;

        else if(left != NULL)                //only left found something, pass it up
         return left;

        return right;                        //right found something, or both NULL -> NULL
    }

    int dist(Node* root, int target)
    {
        if(root == NULL)
         return -1;

        if(root->data == target)
         return 0;

        int left = dist(root->left, target);
        if(left != -1)
         return left + 1;

        int right = dist(root->right, target);
        if(right != -1)
         return right + 1;

        return -1;
    }

    int findDist(Node* root, int a, int b) {

        Node* lca = LCA(root, a, b);

        return dist(lca, a) + dist(lca, b);
    }
};

//dry run for Example 2: a = 77, b = 22
//LCA: at 11 -> left returns 22, right returns 77 -> both non NULL -> LCA = 11
//dist(11, 77) = 2 (11 -> 33 -> 77), dist(11, 22) = 1 (11 -> 22)
//answer = 2 + 1 = 3

//TC: O(n) -> LCA visits every node at most once, and each dist call also visits at most n nodes.
//SC: O(h) -> recursion stack.

//NOTE: when writing conditions after recursion, list the cases by what the children return
//(found / not found), not by their values. write every case first, then merge the ones that
//return the same thing.
