// Burning Tree
https://www.geeksforgeeks.org/problems/burning-tree/1

// Given a binary tree and a target node value, determine the minimum time required to burn the entire
// tree if the target node is set on fire. In one second, the fire spreads from a node to its left child,
// right child, and parent.
// Note: The tree contains unique values.

// Example 1:
// Input:
//           1
//         /   \
//       2      3
//     /  \      \
//    4    5      6
//        / \      \
//       7   8      9
//                   \
//                   10
// target = 8
// Output: 7
// Explanation: t=0: 8, t=1: 5, t=2: 2,7, t=3: 1,4, t=4: 3, t=5: 6, t=6: 9, t=7: 10

// Example 2:
// Input:
//           1
//         /   \
//       2      3
//     /  \      \
//    4    5      7
//   /    /
//  8    10
// target = 10
// Output: 5

//solution:
//fire starts at the target and every second spreads to the left child, right child AND parent.
//but tree nodes don't store their parent, so first we store every node's parent in a map,
//then we can treat the tree like a graph and do BFS from the target.
//each BFS level = 1 second. the number of levels where new nodes catch fire = the answer.

//my first attempt: I tried to find the target with one prev pointer. but one prev only remembers
//the last node visited, not the whole chain of ancestors, and the fire has to go up to the parent,
//then the grandparent and so on. so I switched to a parent map + BFS.

//mistakes I made in the BFS version:
//1. front was taken BEFORE the for loop and never popped -> infinite loop.
//   front = q.front() and q.pop() must be inside the for loop.
//2. the parent check used mp[root] (always the target's parent) instead of mp[front].
//3. fl was never reset, so once true it stayed true and time increased on every level, even the
//   last one where nothing new burns. reset fl = false at the start of each level.
//4. the target wasn't marked visited, so its child would push it back as its parent.
//(also pass the map by reference so it isn't copied.)

//Example:        1
//               / \
//              2   3
//             /     \
//            4       5
//                     \
//                      6
//target = 2
//second 1: 4, 1 | second 2: 3 | second 3: 5 | second 4: 6 -> answer 4

//code:
class Solution {
  public:
    map<Node*,int> vis;
    Node* res = NULL;

    void mapParent(Node* root, int target, map<Node*,Node*>& mp)
    {
        if(root == NULL)
         return;

        if(root->right)
         mp[root->right] = root;

        if(root->left)
         mp[root->left] = root;

        if(root->data == target)
         res = root;

        mapParent(root->left,target,mp);
        mapParent(root->right,target,mp);
    }

    int calcTime(Node* root, map<Node*,Node*>& mp)
    {
        queue<Node*> q;
        q.push(root);
        vis[root] = 1;                      //mark the target as burned

        int time = 0;

        while(!q.empty())
        {
            int size = q.size();
            bool fl = false;                //reset every level

            for(int i=0;i<size;i++)
            {
                auto front = q.front();     //take and pop INSIDE the loop
                q.pop();

                if(front->left && !vis[front->left])
                {
                    q.push(front->left);
                    vis[front->left] = 1;
                    fl = true;
                }

                if(front->right && !vis[front->right])
                {
                    q.push(front->right);
                    vis[front->right] = 1;
                    fl = true;
                }

                if(mp[front] && !vis[mp[front]])     //parent of front, not root
                {
                    q.push(mp[front]);
                    vis[mp[front]] = 1;
                    fl = true;
                }
            }

            if(fl)
             time++;
        }

        return time;
    }

    int minTime(Node* root, int target) {
        map<Node*,Node*> mp;
        mapParent(root,target,mp);
        return calcTime(res,mp);
    }
};

//TC: O(n log n) with map (O(n) with unordered_map) -> every node visited once.
//SC: O(n) -> parent map, visited map, queue.

//NOTE: there's also a one-function DFS solution using "send info up": each call returns
//{height, distance to target}. at each ancestor, candidate = distance + height of the side
//without the target, and the answer is the max candidate. it's harder to get right, so parent map
//+ BFS is the better one to use in an interview.

