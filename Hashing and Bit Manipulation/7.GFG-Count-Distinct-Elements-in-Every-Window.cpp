// Count Distinct Elements in Every Window
// https://practice.geeksforgeeks.org/problems/count-distinct-elements-in-every-window/1

// Given an array of integers and a number k, find the count of distinct elements in every window
// of size k in the array.

// Example 1:
// Input: arr = [1, 2, 1, 3, 4, 2, 3], k = 4
// Output: [3, 4, 4, 3]
// Explanation:
// First window is [1, 2, 1, 3], count of distinct numbers is 3.
// Second window is [2, 1, 3, 4], count of distinct numbers is 4.
// Third window is [1, 3, 4, 2], count of distinct numbers is 4.
// Fourth window is [3, 4, 2, 3], count of distinct numbers is 3.

// Example 2:
// Input: arr = [4, 1, 1], k = 2
// Output: [2, 1]

//solution: (solved myself)
//sliding window with a map that counts how many times each number is in the window, and a count of
//distinct numbers.
//- add a number: mp[x]++, if it becomes 1 it's new -> count++
//- remove a number: mp[x]--, if it becomes 0 it's gone -> count--
//first fill the window from i to i+k-1, push count, then remove arr[i] and move i forward.
//the next round only needs to add one new number on the right.

//mistake I made (caught by dry running): I first wrote while(j < k-1+i). after the inner loop j points
//ONE PAST the last element added, so the window is i to j-1. for it to hold k elements the loop must run
//while j < i+k. with k-1+i the last element of the window was never added.

//code:
class Solution {
  public:
    vector<int> countDistinct(vector<int> &arr, int k) {

        int count = 0;
        unordered_map<int,int> mp;
        vector<int> ans;

        int i=0,j=0;

        while(j<arr.size())
        {
            while(j<k+i)
            {
                mp[arr[j]]++;

                if(mp[arr[j]] == 1)
                 count++;

                j++;
            }

            ans.push_back(count);

            mp[arr[i]]--;
            if(mp[arr[i]] == 0)
            {
                count--;
                mp.erase(arr[i]);
            }

            i++;
        }

        return ans;
    }
};

//TC: O(n) -> every element is added once and removed once.
//SC: O(k) -> map holds at most k numbers.
