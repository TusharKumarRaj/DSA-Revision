// Find Two Non-overlapping Pairs Having Equal Sum in an Array
// https://www.geeksforgeeks.org/find-two-non-overlapping-pairs-having-equal-sum-in-an-array/

// Given an unsorted array of integers, find any two non-overlapping pairs having equal sum.
// Two pairs are non-overlapping if all four indices are different.

// Example 1:
// Input: arr = {8, 4, 7, 8, 4}
// Output: Pair First (4, 8), Pair Second (8, 4)
// Explanation: both sums are 12 and the four indices are different. (any valid answer is fine)

// Example 2:
// Input: arr = {8, 4, 7, 4}
// Output: No such non-overlapping pairs present
// Explanation: (8,4) and (8,4) have equal sum but both use the same 8.

//solution:
//go through every pair (i, j) and store its sum with its indices in a map. when the same sum shows
//up again, check that the two pairs don't share any index, then return them.
//this is O(n^2), and that's the optimal approach here: there are about n^2/2 pairs, and in the
//worst case all of them have to be checked. (brute force checking every pair of pairs is O(n^4).)

//mistake I made: I forgot the non-overlapping check.
//{8, 4, 7, 4}: (0,1) -> 12 stored, (0,3) -> 12 found, but both use index 0 -> overlapping.
//so before returning, check all 4 indices are different.

//code:
vector<pair<int,int>> findPairs(vector<int>& arr)
{
    int n = arr.size();
    unordered_map<int,pair<int,int>> mp;
    vector<pair<int,int>> ans;

    for(int i=0;i<n;i++)
    {
        for(int j=i+1;j<n;j++)
        {
            int sum = arr[i]+arr[j];

            if(mp.find(sum) != mp.end())
            {
                pair<int,int> p = mp[sum];

                if(p.first != i && p.first != j && p.second != i && p.second != j)
                {
                    ans.push_back(p);
                    ans.push_back({i,j});
                    return ans;
                }
            }
            else
             mp[sum] = {i,j};
        }
    }

    return ans;
}

//TC: O(n^2), SC: O(n^2)
