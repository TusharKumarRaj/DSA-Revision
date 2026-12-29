// Longest Subarray with Sum K
// https://practice.geeksforgeeks.org/problems/longest-sub-array-with-sum-k/0

// Given an array arr[] containing integers (positive, negative or zero) and an integer k, find the
// length of the longest subarray whose sum is equal to k. If there is no such subarray, return 0.

// Example 1:
// Input: arr = [10, 5, 2, 7, 1, -10], k = 15
// Output: 6
// Explanation: subarrays with sum 15 are [5, 2, 7, 1], [10, 5] and [10, 5, 2, 7, 1, -10].
// The longest one has length 6.

// Example 2:
// Input: arr = [-5, 8, -14, 2, 4, 12], k = -5
// Output: 5
// Explanation: [-5, 8, -14, 2, 4] has sum -5

// Example 3:
// Input: arr = [10, -10, 20, 30], k = 5
// Output: 0

//solution: (needed hints)
//array can have negative numbers, so a sliding window doesn't work: there's no clear rule for when to
//move the start. prefix sum + map checks every possible start at once.
//we want prefix[i] - prefix[l] = k, so at each index look for (sum - k) among the earlier prefix sums.
//if found at index l, the subarray l+1..i sums to k, length = i - l.
//(same as the zero sum problem, there we looked for sum - 0 = sum.)

//example: [2, 1, 2, 3], k = 6. prefix sums: 2, 3, 5, 8. at i = 3, sum - k = 2, found at index 0 ->
//length 3 ([1, 2, 3]). skipping the first element happens automatically, no pointer moves.

//mistake I made: mp[sum] = i every time. that OVERWRITES the index when a sum repeats (and also
//overwrote mp[0] = -1 when the array had zeros). for the LONGEST subarray we need the EARLIEST index of
//each sum, so store it only the first time.
//[2, 0, 0, 3], k = 3: sums 2, 2, 2, 5. with overwriting mp[2] = 2 -> length 1. with first index only
//mp[2] = 0 -> length 3 ([0, 0, 3]).
//why the earliest index is enough: if sum is 3 at index 2 and 3 again at index 5, the part between adds
//to 0. any subarray using the later index can start from the earlier one instead and be longer with the
//same sum.

//code:
class Solution {
  public:
    int longestSubarray(vector<int>& arr, int k) {

        unordered_map<int,int> mp;

        int sum = 0;
        int ans = 0;
        mp[0] = -1;

        for(int i=0;i<arr.size();i++)
        {
            sum += arr[i];

            if(mp.find(sum-k) != mp.end())
            {
                int length = i - mp[sum-k];
                ans = max(ans,length);
            }

            if(mp.find(sum) == mp.end())
             mp[sum] = i;
        }

        return ans;
    }
};

//TC: O(n), SC: O(n)
//template for any "longest subarray with sum X": mp[0] = -1, look up sum - X, store only the first
//index of each sum.
