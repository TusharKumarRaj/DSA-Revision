// 232. Implement Queue using Stacks

// Implement a first in first out (FIFO) queue using only two stacks. The implemented queue should support all the functions of a normal queue (push, peek, pop, and empty).
// Implement the MyQueue class:

// void push(int x) Pushes element x to the back of the queue.
// int pop() Removes the element from the front of the queue and returns it.
// int peek() Returns the element at the front of the queue.
// boolean empty() Returns true if the queue is empty, false otherwise.

//To maintain queue using stack, we create 2 stacks and say there is an array of nos. from 1 to 5
// say s1 already has [1,2] now to insert 3 we shift [1,2] to s2 so it becomes [2,1] in s2
//then we push3 to s1 -> [3] then bring back the elements from s2 so s1 now = [1,2,3]. Same as queue
//rest is just common sense.

//code:
class MyQueue {
public:
     stack<int> s1;
     stack<int> s2;
    MyQueue() {
       
    }
    
    void push(int x) {
        if(s1.empty())
       {   s1.push(x);
            
           return; //its important for first element insertion.
       }
       
        while(!s1.empty())
         {
            int ele = s1.top();
            s1.pop();

            s2.push(ele);
         }

         s1.push(x);

         while(!s2.empty())
         {
            s1.push(s2.top());
            s2.pop();
         }
    }
    
    int pop() {
        int ele = s1.top();
        s1.pop();

        return ele;
    }

    
    int peek() {
        return s1.top();
    }
    
    bool empty() {
        return s1.empty();
        
    }
};
