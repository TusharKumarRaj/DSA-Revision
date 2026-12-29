// 128. Longest Consecutive Sequence
// https://leetcode.com/problems/longest-consecutive-sequence/

// Given an unsorted array of integers nums, return the length of the longest consecutive elements
// sequence. You must write an algorithm that runs in O(n) time.

// Example 1:
// Input: nums = [100,4,200,1,3,2]
// Output: 4
// Explanation: The longest consecutive elements sequence is [1, 2, 3, 4]. Therefore its length is 4.

// Example 2:
// Input: nums = [0,3,7,2,5,8,4,6,0,1]
// Output: 9

// Example 3:
// Input: nums = [1,0,1,2]
// Output: 3

//solution:
//my approach: put all numbers in a map with value 1. go through the keys, from each key count how many
//consecutive numbers exist (k+1, k+2...) and set their values to 0 so they're not counted again.

//mistakes I made:
//1. TLE with map: while(mp[k+len] == 1) uses [], which INSERTS k+len with value 0 when it's missing.
//   map is sorted, so that new key is bigger and the for loop reaches it later, then it inserts the next
//   key, and so on forever. (with unordered_map the new keys can land in buckets already passed, so it
//   stopped by luck, but inserting while looping over it isn't safe either.)
//   fix: check with find first, find never inserts:
//   while(mp.find(k+len) != mp.end() && mp[k+len] == 1)
//   (can't "reset a value to mp.end()": end() means the key doesn't exist. erasing while looping over the
//   same map with for each breaks the loop.)
//2. wrong answer: did len++ BEFORE mp[k+len] = 0, so I marked the NEXT number as visited before checking
//   it. [1,2,3]: at 1, mp[2] is 1 -> len = 2 -> sets mp[3] = 0 -> check mp[3] -> 0 -> stops at 2.
//   fix: mark first, then len++.
//with both fixes the map version is correct, O(n log n), because the sorted map always starts each run
//from its smallest number. (since map is sorted, I could also just compare each key with the previous one.)

//with unordered_map it gives wrong answers: the loop may start in the MIDDLE of a run.
//[1,2,3] visited as 2, 1, 3: start at 2 -> counts 2,3 -> marks them 0. start at 1 -> mp[2] is 0 -> len 1.
//answer 2 instead of 3.

//optimal: only start counting from a number where num - 1 doesn't exist (start of a run). then each run
//is counted once, from its first number. no marking needed.
//unordered_set: we only need to know if a number exists (O(1) lookup), no value needed. it also removes
//duplicates, so a run start that appears many times isn't counted again for each copy.
//(unordered_map would work the same with find.)

//code:
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {

        unordered_set<int> st(nums.begin(), nums.end());

        int ans = 0;

        for(int num : st)
        {
            if(st.find(num - 1) != st.end())    // not the start of a run, skip
                continue;

            int len = 1;

            while(st.find(num + len) != st.end())   // count the run from its start
                len++;

            ans = max(ans, len);
        }

        return ans;
    }
};

//TC: O(n) -> every number is checked by the while loop at most once overall.
//SC: O(n)

//NOTE: map and unordered_map both start empty. mp[key] on a missing key CREATES it with 0, in both.
//map keeps keys sorted, unordered_map doesn't.
//NOTE: for(auto& ele : mp) -> ele.first is key, ele.second is value. or for(auto& [k, v] : mp).
