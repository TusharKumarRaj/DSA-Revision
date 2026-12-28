// 187. Repeated DNA Sequences
// https://leetcode.com/problems/repeated-dna-sequences/

// The DNA sequence is composed of a series of nucleotides abbreviated as 'A', 'C', 'G', and 'T'.
// For example, "ACGAATTCCG" is a DNA sequence.
// Given a string s that represents a DNA sequence, return all the 10-letter-long sequences
// (substrings) that occur more than once in a DNA molecule. You may return the answer in any order.

// Example 1:
// Input: s = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT"
// Output: ["AAAAACCCCC","CCCCCAAAAA"]

// Example 2:
// Input: s = "AAAAAAAAAAAAA"
// Output: ["AAAAAAAAAA"]

//solution:
//take every 10 letter substring (one starting at each index) and count it in a map.
//when a substring has been seen before, it's a repeated one, add it to a set (so it's added once).

//why it's O(n) and not O(n^2): the substring length is always 10, a fixed number. so substr and
//hashing take ~10 operations each. there are n - 9 substrings -> ~10n = O(n).
//we don't scan the string again for every substring, the map lookup is one quick check.
//(for n = 10^5: ~10^6 operations, very fast.)

//mistake I made: loop condition i < s.size() - 10 skips the last substring.
//a window of length k starting at i ends at i + k - 1, which must be <= n - 1, so i <= n - k.
//for n = 30: last start is 20 (covers 20..29). I got 19 because I counted 29 - 10, but from the
//start to the end of a window is only 9 steps (10 characters), so it's 29 - 9 = 20 = n - k.
//test: "AAAAAAAAAAA" (11 A's) -> with < only index 0 runs, no repeat found. with <= both run.
//how to avoid: check the smallest case, n = 10 (exactly 1 window). the loop must run once.
//i < 0 runs 0 times (wrong), i <= 0 runs once (correct).
//number of windows = n - k + 1.

//if the string is shorter than 10, return empty. this also matters because s.size() is unsigned,
//so s.size() - 10 would wrap around to a huge number instead of going negative.

//NOTE: elements of an unordered_set are const. for(string& dna : ans) doesn't compile,
//use auto&, const string& or string.

//NOTE: the problem says "return the answer in any order", so the order of res doesn't matter.

//code:
class Solution {
public:
    vector<string> findRepeatedDnaSequences(string s) {

        if(s.length() < 10)
         return {};

        unordered_map<string,int> mp;
        unordered_set<string> ans;

        for(int i=0;i<=s.size()-10;i++)
        {
            string dna = s.substr(i,10);

            if(mp.find(dna) != mp.end())
             ans.insert(dna);

            mp[dna]++;
        }

        vector<string> res;

        for(auto& dna : ans)
        {
            res.push_back(dna);
        }

        return res;
    }
};

//TC: O(n) (O(10n)), SC: O(n)
