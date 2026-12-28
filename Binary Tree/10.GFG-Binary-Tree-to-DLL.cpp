// Binary Tree to DLL
https://practice.geeksforgeeks.org/problems/binary-tree-to-dll/1

// Given a Binary Tree (BT), convert it to a Doubly Linked List (DLL) in place. The left and right
// pointers in nodes will be used as previous and next pointers respectively in the converted DLL.
// The order of nodes in DLL must be the same as the order of the given Binary Tree (Inorder).
// The first node of Inorder traversal (leftmost node in BT) must be the head node of the DLL.

// Example 1:
// Input:
//       1
//     /  \
//    3    2
// Output:
// 3 1 2
// 2 1 3

// Example 2:
// Input:
//        10
//       /   \
//      20   30
//    /   \
//   40   60
// Output:
// 40 20 60 10 30
// 30 10 60 20 40

//solution:

//we need to convert the binary tree into a doubly linked list in place, where left acts as prev
//and right acts as next, and the order of nodes in the DLL should be the same as the inorder
//traversal of the tree.

//so we do inorder traversal, and we keep a pointer prev which stores the last node we visited.
//when we visit a node, we link it with prev: root->left = prev and prev->right = root.
//then we move prev to the current node.

//the first node we visit in inorder (the leftmost node) will have prev as NULL, so that node
//is the head of our DLL. we store it in head.

//is it safe to change root->left and prev->right while traversing?
//yes, because when we visit root, its left subtree is already fully visited, so we dont need
//root->left anymore. and prev is the node just before root in inorder, so prev's right subtree
//is also already fully visited, so changing prev->right is safe too.

//IMPORTANT: head and prev must be passed by reference (Node*&).
//Node* only lets us change the node it points to (prev->right = ...), not the pointer itself.
//when we do prev = root, we change the pointer, so without & only the local copy changes and
//the caller's prev stays at the old node, which overwrites/loses nodes.

//Example:      10
//             /  \
//            5    20
//           / \
//          2   7
//inorder: 2 5 7 10 20
//visit 2 -> prev is NULL so head = 2, prev = 2
//visit 5 -> 5->left = 2, 2->right = 5, prev = 5
//visit 7 -> 7->left = 5, 5->right = 7, prev = 7
//visit 10 -> 10->left = 7, 7->right = 10, prev = 10
//visit 20 -> 20->left = 10, 10->right = 20, prev = 20
//DLL: 2 <-> 5 <-> 7 <-> 10 <-> 20

//code:
/* Structure for tree and linked list
class Node {
  public:
    int data;
    Node *left, *right;

    Node(int x) {
        data = x;
        left = right = nullptr;
    }
};*/
class Solution {
  public:

    void inorder(Node* root, Node*& head, Node*& prev)
    {
        if(root == NULL)
         return;

         inorder(root->left,head,prev);

         if(prev == NULL)
           head = root;

         else{

             root->left = prev;
             prev->right = root;
         }

         prev = root;

         inorder(root->right,head,prev);

    }

    Node* treeToDLL(Node* root) {

        Node* head = NULL;
        Node* prev = NULL;

        inorder(root,head,prev);

        return head;

    }
};

//TC: O(n) -> we visit every node once.
//SC: O(h) -> recursion stack goes as deep as the height of the tree, no extra nodes created.

//NOTE: we can also use member variables(inside the class but outside functions) 
//for head and prev instead of passing by reference.

// NOTE2: If using member vars in code then must reset them after one function call,
// inside the function otherwise they will be carrying values of previous call.