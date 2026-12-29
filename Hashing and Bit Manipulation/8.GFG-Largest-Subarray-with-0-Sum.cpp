// Largest Subarray with 0 Sum
// https://practice.geeksforgeeks.org/problems/largest-subarray-with-0-sum/1

// Given an array having both positive and negative integers, find the length of the largest
// subarray with sum 0.

// Example 1:
// Input: arr = [15, -2, 2, -8, 1, 7, 10, 23]
// Output: 5
// Explanation: the largest subarray with sum 0 is [-2, 2, -8, 1, 7]

// Example 2:
// Input: arr = [2, 10, 4]
// Output: 0
// Explanation: there is no subarray with sum 0

// Example 3:
// Input: arr = [1, 0, -4, 3, 1, 0]
// Output: 5
// Explanation: the subarray is [0, -4, 3, 1, 0]

//solution: (solved myself)
//keep a running prefix sum. if the same prefix sum appears again, the part between the two positions
//adds up to 0. length = i - (index where that sum first appeared).
//store each sum only the FIRST time we see it, so we always get the earliest index -> longest subarray.
//if the sum itself is 0, the subarray from index 0 to i sums to 0 -> length i+1.

//it works for subarrays in the middle too: [15, 5, -5, 2] -> sums 15, 20, 15. sum 15 comes back at
//index 2, so indices 1..2 = [5, -5] sum to 0. it doesn't have to be the first sum, ANY earlier sum works,
//because the map stores every prefix sum seen so far.

//mistake I made: I added an extra condition at the end (if sum == 0 && arr[i] == 0, mp[0] = i). it never
//did anything: mp[0] is only read in the else branch, which runs only when sum != 0. for [0,0] the
//sum == 0 branch already gives i+1 every time.

//cleaner way: put mp[0] = -1 before the loop.
//line of thinking: sum of arr[l+1..i] = prefix[i] - prefix[l]. a subarray starting at index 0 means
//l = -1, and the sum of nothing (empty prefix before the array) is 0. so the missing earlier prefix is
//"sum 0 at index -1". adding it to the map makes subarrays from index 0 work like every other subarray,
//no special case needed.
//rule: when a special case is "it starts at the beginning", ask what the value is before index 0 and
//put it in the map.

//code:
class Solution {
  public:
    int maxLength(vector<int>& arr) {

        unordered_map<int,int> mp;
        int sum = 0;
        int ans = 0;

        mp[0] = -1;

        for(int i=0;i<arr.size();i++)
        {
            sum += arr[i];

            if(mp.find(sum) != mp.end())
             ans = max(ans, i - mp[sum]);
            else
             mp[sum] = i;
        }

        return ans;
    }
};

//TC: O(n), SC: O(n)
