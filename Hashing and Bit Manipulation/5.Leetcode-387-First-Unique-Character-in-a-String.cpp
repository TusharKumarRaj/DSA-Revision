// 387. First Unique Character in a String
// https://leetcode.com/problems/first-unique-character-in-a-string/

// Given a string s, find the first non-repeating character in it and return its index.
// If it does not exist, return -1.

// Example 1:
// Input: s = "leetcode"
// Output: 0
// Explanation: the character 'l' at index 0 is the first character that does not occur at any other index.

// Example 2:
// Input: s = "loveleetcode"
// Output: 2

// Example 3:
// Input: s = "aabb"
// Output: -1

//solution:
//count every character in an array of 26. then go through the STRING again and return the index
//of the first character whose count is 1.

//mistakes I made:
//1. first I looped over the count array (vec) in the second loop. but vec has no index from the
//   string, so there was nothing to return.
//2. then I made a vector of pairs (count, index) and returned from there. but the count array is
//   in alphabetical order, so it returns the first unique letter alphabetically, not the first
//   unique letter in the string.
//fix: loop over the string the second time, not the count array.

//code:
class Solution {
public:
    int firstUniqChar(string s) {

        vector<int> vec(26,0);

        for(int i=0;i<s.length();i++)
        {
            vec[s[i]-'a']++;
        }

        for(int i=0;i<s.length();i++)
        {
            if(vec[s[i]-'a'] == 1)
             return i;
        }

        return -1;
    }
};

//TC: O(n), SC: O(1) (always 26 slots)
