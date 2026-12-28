// Key Pair
// https://practice.geeksforgeeks.org/problems/key-pair/0

// Given an array arr[] of integers and a target, check whether there are two elements (at two
// different indices) whose sum is exactly equal to target.

// Example 1:
// Input: arr = [1, 4, 45, 6, 10, 8], target = 16
// Output: true
// Explanation: 6 + 10 = 16

// Example 2:
// Input: arr = [1, 2, 4, 3, 6], target = 11
// Output: false
// Explanation: no pair makes a sum of 11

//solution:
//for every number arr[i], we need to know if (target - arr[i]) exists somewhere else in the array.
//store every number with its index in a map, then for each i check if target - arr[i] is in the
//map AND it's at a different index (so we don't use the same element twice).

//mistakes I made:
//1. first I used a for each loop and did mp[num]++. that stores counts, so there's no index to
//   compare, and I can't tell if the pair is the same element used twice.
//2. then I stored indices but still used a for each loop in the second loop and checked
//   mp[target-num] != mp[num]. that compares two stored indices, not the current position.
//   (with duplicates both are the last stored index, so it can be wrong.)
//3. then I used an index loop but checked mp[arr[i]] != i. that looks up the CURRENT number,
//   not its pair. the pair is target - arr[i].
//correct check: mp[target - arr[i]] != i -> the pair's index is different from the current one.

//how to avoid: say out loud what each lookup means. "I want the index of the OTHER number
//(target - arr[i]) and compare it with MY index (i)."

//code:
class Solution {
  public:
    bool twoSum(vector<int>& arr, int target) {

        unordered_map<int,int> mp;

        for(int i =0; i<arr.size(); i++)
        {
            mp[arr[i]] = i;
        }

        for(int i =0 ;i<arr.size();i++)
        {
            if(mp.find(target-arr[i]) != mp.end() && mp[target-arr[i]]!=i)
             return true;
        }

        return false;
    }
};

//TC: O(n), SC: O(n)
