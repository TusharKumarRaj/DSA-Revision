// Subtraction in Linked List

// You are given two linked lists that represent two large positive numbers. Each node holds a single digit and the most significant digit comes first.
// Subtract the smaller number from the larger one and return the head of the linked list representing the result.
// Note: The lists may contain leading zeros. The result should not contain leading zeros (if the result is 0, return a single node with value 0).

// Examples:
// Input: head1 = 1 -> 0 -> 0, head2 = 1 -> 2
// Output: 8 -> 8
// Explanation: 100 - 12 = 88

// Input: head1 = 0 -> 0 -> 6 -> 3, head2 = 7 -> 1 -> 0
// Output: 6 -> 4 -> 7
// Explanation: 710 - 63 = 647

// Constraints:
// 1 <= size of both lists <= 10^5
// 0 <= node->data <= 9

//Solution: we start same as addition, first reverse the 2 linked list, but wait, before that 
//we need to know which of the two is bigger. I used 2 vars c1 and c2 and used them for size of LL
//though my code might give one less than the size still its fine because both are one less.
//second scenario can be same size, so then I use while loop and compare their values/datas
//whoever comes out as bigger I do c1/2++ , also handled the case for both equal.

//Now we need to write the function for subtraction, so I define a variable borrow = 0;
// I go in a while loop which runs till bigger of the two is exhausted. I define diff
//and diff = temp1->data - borrow , so whatever be the value it will be reduced by 1 if
//borrow existed in previous iteration, also after it I reset borrow to 0. then there 
// is a if condition for if(temp2!=NULL) then we do diff-=temp2->val and temp2->next = temp2 
// now diff can be negative as well and thats ok because after this we do if(diff<0) -> 
// diff+=10 and borrow = 1, so we get a borrow and next value will be decreased by 1.
//finally just create a node next to the dummy node and give it value = diff.
//and lastly move pointers 1 ahead; [NOTICE that we dont move temp2 outside of the if(temp2) block
// it is because we might do NULL->next when temp2 is already NULL.

//Now in the main code I just reverse the two LLs and subtract them then reverse the result back.

//still one issue presists, what if our result has leading zeroes.

//I write a function to remove that and it return NULL if the answer itself was 0.


//code:
/*
Structure of LinkedList node
struct Node {
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = nullptr;
    }
};
*/

class Solution {
  public:
  
    Node* reverseLL(Node* head)
    {
        Node* curr = head;
        Node* prev = NULL;
        
        while(curr!=NULL)
        {
            Node* next = curr->next;
            
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        
        return prev;
    }
    
    Node* subtractNodes(Node* head1, Node* head2)
    {
        Node* temp1 = head1;
        Node* temp2 = head2;
        
        Node dummy(0);
        
        Node* temp = &dummy;
        
        int borrow = 0;
        
        while(temp1!=NULL)
        {
            int diff = temp1->data - borrow;
            borrow = 0;
            
            if(temp2!=NULL)
            {
                diff-=temp2->data;
                temp2 = temp2->next;
            }
            
            if(diff<0)
            {
                diff+=10;
                borrow = 1;
                
            }
            
            temp->next = new Node(diff);
            temp = temp->next;
            
            temp1 = temp1->next;

        }
        
        return dummy.next;
    }
   
    Node* removeZero(Node* head)
    {
        while(head!=NULL && head->data == 0)
         {
             head = head->next;
             
         }
         
         return head;
    }
    
    Node* subLinkedList(Node* head1, Node* head2) {
        // code here
        
        int c1,c2=0;
        
        Node* temp = head1;
        
        while(temp!=NULL)
        {
            c1++;
            temp=temp->next;
        }
        
        temp = head2;
        
        while(temp!=NULL)
        {
            c2++;
            temp=temp->next;
        }
        
        if(c1==c2)
        {
            Node* temp1 = head1;
            Node* temp2 = head2;
            
          while(temp1!=NULL && temp2!=NULL && temp1->data == temp2->data)
          {
              temp1=temp1->next;
              temp2=temp2->next;
              
          }
          
          if(temp1!=NULL && temp2!=NULL && temp1->data > temp2->data)
           c1++;
           
           
          else
           c2++;
        }
        
        head1 = reverseLL(head1);
        head2 = reverseLL(head2);
        
        Node* ans = c1>c2? subtractNodes(head1,head2) : subtractNodes(head2,head1);
        
        ans = reverseLL(ans);
        
        ans = removeZero(ans);
        
        
        return ans==NULL? new Node(0) : ans;
        
        
    }
};


//TC - O(n1+n2), quite obvious. we walk down both the lists seperately. The while loop in
//subtractNode moves n1 times for n1>n2. even O(max(n1,n2)) is correct.

//SC - O(1)
