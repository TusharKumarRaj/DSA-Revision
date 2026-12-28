// Given an Array of Pairs, Find All Symmetric Pairs in It
// https://www.geeksforgeeks.org/given-an-array-of-pairs-find-all-symmetric-pairs-in-it/

// Two pairs (a, b) and (c, d) are symmetric if b = c and a = d. For example (10, 20) and (20, 10).
// Given an array of pairs, find all symmetric pairs in it.
// The first elements of all pairs are distinct.

// Example 1:
// Input: arr = [[10, 20], [30, 40], [20, 10], [50, 60]]
// Output: [[10, 20]]
// Explanation: (10, 20) and (20, 10) are symmetric. we report the one that came first.

// Example 2:
// Input: arr = [[5, 8], [7, 9], [8, 5], [9, 7], [6, 10]]
// Output: [[5, 8], [7, 9]]

//solution:
//first idea: two maps, one for first values and one for second values, then cross check.
//wrong because it loses the link between the two numbers in the SAME pair.
//[[1,2],[2,3],[3,1]]: every number is in both maps, but there's no symmetric pair.

//the first elements are distinct, so ONE map is enough: key = first, value = second.
//for a pair (a, b), (b, a) exists if the map has key b AND mp[b] == a.
//check first and insert after while going through the array once, so each symmetric pair is found
//only once (when we reach its second half).
//we find the match at the second half (e.g. [8,5]), but the output shows the first one ([5,8]),
//so push {second, first}. and collect all pairs, don't return after the first one.

//code:
vector<pair<int,int>> symmetricPairs(vector<pair<int,int>>& arr)
{
    unordered_map<int,int> mp;
    vector<pair<int,int>> ans;

    for(int i=0;i<arr.size();i++)
    {
        if(mp.find(arr[i].second) != mp.end() && mp[arr[i].second] == arr[i].first)
           ans.push_back({arr[i].second, arr[i].first});

        mp[arr[i].first] = arr[i].second;
    }

    return ans;
}

//TC: O(n), SC: O(n)
