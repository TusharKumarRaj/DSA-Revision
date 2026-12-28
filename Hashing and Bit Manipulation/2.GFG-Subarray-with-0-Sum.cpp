// Subarray with 0 Sum
// https://practice.geeksforgeeks.org/problems/subarray-with-0-sum/0

// Given an array of integers (positive, negative or zero), find whether there is a subarray
// (of size at least one) whose sum is 0.

// Example 1:
// Input: arr = [4, 2, -3, 1, 6]
// Output: true
// Explanation: 2 + (-3) + 1 = 0

// Example 2:
// Input: arr = [4, 2, 0, 1, 6]
// Output: true
// Explanation: the single element 0 is a subarray with sum 0

// Example 3:
// Input: arr = [1, 2, -1]
// Output: false

//solution: (couldn't come up with it myself, learned the prefix sum idea from a video)
//keep a running prefix sum. if the same prefix sum appears twice, the numbers between those two
//positions add up to 0.
//prefix at j = prefix at i -> sum of arr[i+1..j] = 0.
//also if the prefix sum itself becomes 0, the subarray from index 0 to here sums to 0.
//(I came up with the sum == 0 check myself before the video explained it.)

//mistake I made: I stored the ELEMENT in the map (mp[arr[i]]++) instead of the prefix sum
//(mp[sum]++). for [5, -4, -3, -1] it returned true wrongly:
//prefix sums are 5, 1, -2, -3. but -3 was in the map as an element, so it matched.
//the real prefix sums never repeat, so the answer is false.

//code:
class Solution {
  public:
    bool subArrayExists(vector<int>& arr) {

        unordered_map<int,int> mp;
        int sum = 0;

        for(int i=0;i<arr.size();i++)
        {
            sum += arr[i];

            if(mp.find(sum) != mp.end() || sum == 0)
              return true;

            mp[sum]++;
        }

        return false;
    }
};

//TC: O(n), SC: O(n)
