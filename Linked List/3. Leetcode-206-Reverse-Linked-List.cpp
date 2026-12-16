// 206. Reverse Linked List

// Given the head of a singly linked list, reverse the list, 
// and return the reversed list.

// Example 1:
// Input: head = [1,2,3,4,5]
// Output: [5,4,3,2,1]

// Example 2:
// Input: head = [1,2]
// Output: [2,1]

// Example 3:
// Input: head = []
// Output: []

// Constraints:
// The number of nodes in the list is the range [0, 5000].
// -5000 <= Node.val <= 5000

//Solved recursively:
//Recursion will always go to the end of the linked list
//so we will put a basecase to return last node when node== NULL or node->next==NULL
//Then we can just write head->next->next = head which means
//the next of next node of 2nd last node so next of last node = 2nd last node
//also we do head->next = Null , to make 2nd last node point to null 
//so we can shift it to 3rd last node in next call and so on
//finally on first node it will point to null and that is required
//in the end we return the last node of the linked list in every call

//code:
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* helper(ListNode* head)
    {
        if(head == NULL || head->next == NULL)
         return head;

        ListNode* newHead = helper(head->next); //stays as last node for every call

        head->next->next = head;

        head->next = NULL;

        return newHead;

    }

    ListNode* reverseList(ListNode* head) {

        return helper(head);
        
    }
};

//TC -> O(n) every node is visited once
//SC -> O(n) recursion stack space