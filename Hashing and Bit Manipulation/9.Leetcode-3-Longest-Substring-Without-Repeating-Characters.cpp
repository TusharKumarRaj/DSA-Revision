// 3. Longest Substring Without Repeating Characters
// https://leetcode.com/problems/longest-substring-without-repeating-characters/

// Given a string s, find the length of the longest substring without duplicate characters.

// Example 1:
// Input: s = "abcabcbb"
// Output: 3
// Explanation: The answer is "abc", with the length of 3.

// Example 2:
// Input: s = "bbbbb"
// Output: 1
// Explanation: The answer is "b", with the length of 1.

// Example 3:
// Input: s = "pwwkew"
// Output: 3
// Explanation: The answer is "wke", with the length of 3.
// Notice that the answer must be a substring, "pwke" is a subsequence and not a substring.

//solution: (solved myself, correct on first try)
//sliding window with a frequency map. move j to the right and add s[j]. if s[j] is already in the window,
//shrink from the left (remove s[i], i++) until it isn't. then the window i..j has no repeats, update ans.

//NOTE: an unordered_map with characters is O(1) space too, because there are at most 256 different
//characters, so it can never hold more than 256 entries. an array int freq[256] is a bit faster (no
//hashing). with size 256 index directly: freq[s[j]]++. "- 'a'" is only for a size 26 array when the
//string has only lowercase letters. this problem has letters, digits, symbols and spaces -> use 256.

//code:
class Solution {
public:
    int lengthOfLongestSubstring(string s) {

        int i = 0;
        int j = 0;

        int ans = 0;
        int curr = 0;

        unordered_map<char,int> mp;

        while(j<s.length())
        {
            while(mp[s[j]] == 1)
            {
                mp[s[i]]--;
                i++;
            }
            mp[s[j]]++;

            curr = j-i+1;

            ans = max(ans,curr);
            j++;
        }

        return ans;
    }
};

//TC: O(n) -> i and j each move forward at most n times.
//SC: O(1) -> at most 256 characters.
