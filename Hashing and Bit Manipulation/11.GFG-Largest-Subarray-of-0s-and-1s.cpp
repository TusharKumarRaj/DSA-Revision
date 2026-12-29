// Largest Subarray of 0s and 1s
// https://practice.geeksforgeeks.org/problems/largest-subarray-of-0s-and-1s/1

// Given an array arr of 0s and 1s, find the length of the largest subarray with an equal number of
// 0s and 1s.

// Example 1:
// Input: arr = [1, 0, 1, 1, 1, 0, 0]
// Output: 6
// Explanation: arr[1...6] has three 0s and three 1s.

// Example 2:
// Input: arr = [0, 0, 1, 1, 0]
// Output: 4

// Example 3:
// Input: arr = [0]
// Output: 0

//solution:
//my first attempt counted 0s and 1s from the start and then from the end. but that only checks
//prefixes and suffixes, not subarrays in the middle.
//then I thought of i, j (sliding window), but there's no clear rule for when to move i.

//trick: treat every 0 as -1. then a subarray with equal 0s and 1s has sum 0. so it becomes exactly
//"largest subarray with 0 sum", which I solved myself earlier today.
//pattern: "equal number of two kinds of things" -> count one as +1 and the other as -1 -> "sum = 0".
//(equal 0s and 1s, equal vowels and consonants, balance of two letters...)

//a repeated sum that isn't 0 is also correct: [1, 1, 0, 1] -> [1, 1, -1, 1], sums 1, 2, 1, 2.
//sum 2 at index 1 and again at index 3 -> indices 2..3 = [0, 1] -> one 0 and one 1. the value of the
//sum doesn't matter, what matters is it came back to the same value, so everything between cancelled out.

//mistakes I made:
//1. wrote if(mp[sum] != mp.end()). mp[sum] is an int, it can't be compared with end().
//   use mp.find(sum) != mp.end().
//2. forgot to store the sum (else mp[sum] = i), so only subarrays starting at index 0 were found.

//NOTE: I forgot the logic of the zero sum problem I had solved a few hours before. the idea in one line:
//"same prefix sum twice -> the part in between sums to 0". re-solving old problems from scratch is what
//makes them stick.

//code:
class Solution {
  public:
    int maxLen(vector<int> &arr) {

        unordered_map<int,int> mp;

        int sum = 0;
        int ans = 0;

        mp[0] = -1;

        for(int i=0;i<arr.size();i++)
        {
            if(arr[i] == 0)
             sum -= 1;
            else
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
