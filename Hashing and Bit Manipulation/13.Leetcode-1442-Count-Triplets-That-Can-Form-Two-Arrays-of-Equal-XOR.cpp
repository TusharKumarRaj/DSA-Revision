// 1442. Count Triplets That Can Form Two Arrays of Equal XOR
// https://leetcode.com/problems/count-triplets-that-can-form-two-arrays-of-equal-xor/

// Given an array of integers arr. We want to select three indices i, j and k where
// (0 <= i < j <= k < arr.length).
// Let's define a and b as follows:
// a = arr[i] ^ arr[i + 1] ^ ... ^ arr[j - 1]
// b = arr[j] ^ arr[j + 1] ^ ... ^ arr[k]
// Note that ^ denotes the bitwise-xor operation.
// Return the number of triplets (i, j and k) where a == b.

// Example 1:
// Input: arr = [2,3,1,6,7]
// Output: 4
// Explanation: The triplets are (0,1,2), (0,2,2), (2,3,4) and (2,4,4)

// Example 2:
// Input: arr = [1,1,1,1,1]
// Output: 10

//solution: (needed help understanding the question)
//pick i < j <= k. a = XOR of arr[i..j-1] (left part), b = XOR of arr[j..k] (right part).
//count the triplets where a == b.
//my first attempt checked if arr[i] ^ arr[j] is some element of the array, a different problem.

//observation:
//1. x ^ x = 0, so if a == b then a ^ b = 0.
//2. a ^ b = XOR of the whole stretch arr[i..k].
//so a == b exactly when XOR of arr[i..k] is 0.
//3. once the whole stretch XORs to 0, EVERY split point j works (the two halves always cancel).
//j goes from i+1 to k -> k - i triplets.
//so: find every stretch arr[i..k] with XOR 0 and add k - i.

//example [2, 3, 1]: 2 ^ 3 ^ 1 = 0, so i = 0, k = 2 gives 2 - 0 = 2 triplets:
//j = 1: [2] | [3,1] -> 2 and 2. j = 2: [2,3] | [1] -> 1 and 1.

//mistake I made: the running XOR started from arr[i+1], so it left out arr[i], the start of the stretch.
//fix: start with sum = arr[i]. (the inner loop's j plays the role of k.)

//code:
class Solution {
public:
    int countTriplets(vector<int>& arr) {

        int n = arr.size();
        int ans = 0;

        for(int i=0;i<n;i++)
        {
            int sum = arr[i];
            for(int j=i+1;j<n;j++)
            {
               sum = sum ^ arr[j];

               if(sum == 0)
                ans = ans + j - i;
            }
        }

        return ans;
    }
};

//TC: O(n^2) (n <= 300, fast enough), SC: O(1)
//(can be made O(n) with prefix XOR + map, same idea as prefix sum.)
