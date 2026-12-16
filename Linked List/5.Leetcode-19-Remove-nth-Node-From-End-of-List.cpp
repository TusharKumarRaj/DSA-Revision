// 19. Remove Nth Node From End of List

// Given the head of a linked list, remove the nth node from the end of the list and return its head.

// Example 1:
// Input: head = [1,2,3,4,5], n = 2
// Output: [1,2,3,5]

// Example 2:
// Input: head = [1], n = 1
// Output: []

// Example 3:
// Input: head = [1,2], n = 1
// Output: [1]
 

// Constraints:
// The number of nodes in the list is sz.
// 1 <= sz <= 30
// 0 <= Node.val <= 100
// 1 <= n <= sz

//Solution: 
//1. Reverse the LL
//2. Jump ptr to the (n-1)th node using loop, so you can do curr = ptr->next
//3. Write steps for ptr to point at next of its next node 
//4. point curr to NULL
//5. delete curr.

//NOTE: We create a dummy node in our code in the case we have to remove the last node. 
//without dummy node we wont be able to do it after reversing because there is no previous node to it
class Solution {
public:
    ListNode* reverseLL(ListNode* head)
    {
        ListNode* prev = NULL;
        ListNode* curr = head;

        while(curr!=NULL)
        {
            ListNode* next = curr->next;

            curr->next = prev;
            prev=curr;
            curr=next;
        }

        return prev;


    }

    ListNode* removeNthFromEnd(ListNode* head, int n) {

        ListNode* rev = reverseLL(head);

        ListNode dummy(0,rev); //Creates a dummy node with val 0 and dummy->next = rev

        ListNode* temp = &dummy; //create a pointer to the node

        for(int i=1;i<n;i++)
        {
            temp = temp->next; //will stay one behind because starts from dummy.
        }

        ListNode* curr = temp->next;
        temp->next = temp->next->next;

        curr->next = NULL;
        delete curr;

        head = reverseLL(dummy.next);


        return head;
        
    }
};
//TC -> O(n) n-> length of LL
//SC -> O(1)

//One pass Solution:

//1.create 2 pointers, move one n ahead.
//2. move both pointers together until the 2nd one's next = NULL
//this way the 2nd pointer will point to nth node from back

//NOTE: we will start with dummy node so 2nd pointer ends up at one behind the required node.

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
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        
        ListNode dummy(0,head);

        ListNode* first = &dummy;
        ListNode* second = &dummy;


        for(int i=0;i<n;i++)
        {
            first = first->next;
        }

        while(first->next!=NULL)
        {
            first=first->next;
            second=second->next;
        }

        ListNode* curr = second->next;
        second->next = second->next->next;
        curr->next = NULL;

        delete curr;

        return dummy.next;
    }
};

//here also we return dummy.next in case first node gets removed

//also the for loop starts with 0 here but in prev method with 1. run and understand why

//TC -> O(1), SC-> O(1).