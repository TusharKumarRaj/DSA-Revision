// 234. Palindrome Linked List

// Given the head of a singly linked list, return true if it is a palindrome or false otherwise.

// Example 1:
// Input: head = [1,2,2,1]
// Output: true

// Example 2:
// Input: head = [1,2]
// Output: false

// constraints:
// The number of nodes in the list is in the range [1, 105].
// 0 <= Node.val <= 9

// Follow up: Could you do it in O(n) time and O(1) space?

//BF: store all nodes in array and check for palindrome

//OPT: Find middle of the LL using slow-fast approach, then put 2 pointers
//one equal to head and other is the pointer to start of reversed LL
//then compare all nodes one by one.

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
    ListNode* reverseLinkedList(ListNode* head)
    {
        ListNode* curr = head;
        ListNode* prev = NULL;

        while(curr!=NULL)
        {
           ListNode* next = curr->next; //defined this outside scope as next = head->next
           curr->next = prev; //but that caused issue when linked list is of size 1 because
           prev=curr;        //slow-fast returns null and we do null->next, so keeping it inside            
           curr=next;        //scope is better.(the head here is slow and not head of question)
            
        }
         return prev;
    }

    bool isPalindrome(ListNode* head) {

        ListNode* slow = head;
        ListNode* fast = head;

        while(fast!=NULL)
        {
           slow = slow->next;
           fast = fast->next;

           if(fast!=NULL)
           fast = fast->next; //check for null->next

        }

        slow = reverseLinkedList(slow); //yeah.

        ListNode* temp = head;

        while(temp!=NULL && slow!=NULL) //we need to check either for null because LL can be of
        {                               //odd size and then one extra node will be there
              if(temp->val != slow->val) //which we dont need to check.
               return false;
               
               temp = temp->next;
               slow = slow->next;
        }

        return true;
        
    }
};
//2 and 3 are coevered in this only,