// 1569. Number of Ways to Reorder Array to Get Same BST
https://leetcode.com/problems/number-of-ways-to-reorder-array-to-get-same-bst

// Given an array nums that represents a permutation of integers from 1 to n. We are going to construct
// a binary search tree (BST) by inserting the elements of nums in order into an initially empty BST.
// Find the number of different ways to reorder nums so that the constructed BST is identical to that
// formed from the original array nums.
// For example, given nums = [2,1,3], we will have 2 as the root, 1 as a left child, and 3 as a right
// child. The array [2,3,1] also yields the same BST but [3,2,1] yields a different BST.
// Return the number of ways to reorder nums such that the BST formed is identical to the original BST.
// Since the answer may be very large, return it modulo 10^9 + 7.

// Example 1:
// Input: nums = [2,1,3]
// Output: 1
// Explanation: We can reorder nums to be [2,3,1] which will yield the same BST.

// Example 2:
// Input: nums = [3,4,5,1,2]
// Output: 5
// Explanation: [3,1,2,4,5], [3,1,4,2,5], [3,1,4,5,2], [3,4,1,2,5], [3,4,1,5,2]

// Example 3:
// Input: nums = [1,2,3]
// Output: 0

//solution:
//we insert the numbers into a BST one by one. we need to count how many OTHER orders of the same
//numbers build exactly the same tree.

//observations (using example 2: [3,4,5,1,2]):
//          3
//         / \
//        1   4
//         \   \
//          2   5
//1. the first number must stay first, because the first number inserted becomes the root.
//2. the rest splits into two groups:
//   smaller than root -> left group [1,2], bigger than root -> right group [4,5]
//   we find them with one loop over the rest of the array, comparing each number with the root.
//   going in order keeps each group's original order.
//3. inside each group the order matters: in [1,2], 1 must come before 2, otherwise 2 becomes the
//   left child of 3 and the tree changes. same for 4 before 5.
//   but between the groups it doesn't matter: left numbers and right numbers go to different sides
//   of the root, so they can be mixed in any way, as long as each group keeps its own order.

//counting for example 2:
//after the root there are 4 positions:   3  _  _  _  _
//we choose which 2 of those 4 positions the left group (1,2) takes. the right group (4,5) fills
//the other 2. each group goes in its own fixed order, so one choice of positions = one arrangement.
//C(4,2) = 6 ways.
//(C only chooses WHICH positions, not the order inside them. for positions {2,4} we always put 1 in
//the earlier one and 2 in the later one, so "2 before 1" never happens. that's combination vs
//permutation: positions are chosen as a set.)
//3 1 2 4 5 (original), 3 1 4 2 5, 3 1 4 5 2, 3 4 1 2 5, 3 4 1 5 2, 3 4 5 1 2
//6 orders including the original, so answer = 6 - 1 = 5.

//recursion: the left group [1,2] is a smaller version of the same problem (own root, own left and
//right groups). same for [4,5]. here each has only 1 valid order.
//if left had 2 valid orders and right had 3, then for each of the 6 position choices we can use any
//valid left order and any valid right order: 6 x 2 x 3 = 36.
//ways(arr) = C(n-1, size of left) x ways(left) x ways(right)
//answer = ways(nums) - 1
//subtract 1 only ONCE at the very end (for the original order). inside the recursion, ways(left)
//and ways(right) must include the original order, because it's one of the valid ways for that group.

//the split doesn't have to be equal. C(n-1, L) uses the actual size of the left group.
//root + 3 left + 2 right: 5 positions, choose 3 for left -> C(5,3) = 10.
//4 left, 0 right -> C(4,4) = 1 (only one group, nothing to mix).

//base case: a group with 0, 1 or 2 numbers has exactly 1 valid order.
//- 0 numbers: 1 way (arrange nothing)
//- 1 number: only one way to place it
//- 2 numbers e.g. [1,2]: the first must be the root of this small subtree, the second goes under it.
//  [2,1] would make 2 the root, a different tree. so only 1 order.

//why left.size() in C[n-1][left.size()]: we choose positions for the left group, which has
//left.size() numbers. (right.size() gives the same result since C(n,k) = C(n,n-k).)

//building C (the nCk values):
//C[n][k] = number of ways to choose k items from n. n can be 1000, so we can't use factorials
//directly. we build a table once at the start (buildC), and ways() just looks values up.
//C is declared as a member variable, filled by buildC, and buildC is called first in numOfWays,
//so C is ready before ways() uses it.

//the rule (pascal's triangle): C(i,j) = C(i-1,j-1) + C(i-1,j)
//why: to choose j items from i, look at the last item:
//- take it -> choose j-1 more from the other i-1 -> C(i-1,j-1)
//- skip it -> choose all j from the other i-1 -> C(i-1,j)
//example with A,B,C, choose 2: picks with C: {A,C},{B,C} = C(2,1) = 2,
//picks without C: {A,B} = C(2,2) = 1, total 3 = C(3,2).
//base case: C[i][0] = 1 (choosing 0 items = 1 way, pick nothing), so C[0][0] = 1.
//cells right of the diagonal stay 0 (can't choose more items than you have).
//        j=0  j=1  j=2  j=3  j=4
//i=0      1
//i=1      1    1
//i=2      1    2    1
//i=3      1    3    3    1
//i=4      1    4    6    4    1
//C[4][2] = C[3][1] + C[3][2] = 3 + 3 = 6

//factorial formula vs table: both give the same number. C(n,k) = n!/(k!(n-k)!) comes from arranging
//all n items (n! orders) and dividing out the orders that don't matter (inside the pick and inside
//the leftover). but 1000! overflows and dividing under % MOD needs an extra trick (modular inverse).
//the table uses only addition, so % MOD works at every step.

//why % MOD: the problem says the answer can be very large. n up to 1000: if the root has 499 on each
//side, just C(998,499) is about 4^499 = 2^998 ~ 10^300 (using 2^10 ~ 10^3), a 300 digit number.
//long long only holds about 19 digits. % MOD at every step keeps the numbers small.
//(every multiple of MOD gives 0 after % MOD, so answers with the same remainder count as equal.
//that's by design: the problem only asks for the answer modulo MOD.)

//why long long: after % MOD each value is < 10^9 + 7 and fits in int (max ~2.1 x 10^9). but
//C[...] * L multiplies two of them -> up to ~10^18, which overflows int. long long holds up to
//~9.2 x 10^18, then % MOD brings it back down before multiplying by R.
//rule: modulo 10^9+7 + multiplying values -> use long long.

//why (ways(nums) - 1 + MOD) % MOD: ways(nums) is already % MOD, so it can be 0 (if the real count
//is an exact multiple of MOD). then 0 - 1 = -1, and in C++ -1 % MOD stays -1 -> wrong.
//example with MOD = 10: real ways = 20, stored as 0. answer should be 19 % 10 = 9.
//0 - 1 = -1 (wrong), (0 - 1 + 10) % 10 = 9 (correct).
//+ MOD is only needed because of the subtraction. without the -1 nothing can go negative.

//mistake I made in buildC: inner loop was for(j=1; j<n; j++). when i = 0 it still ran with j = 1,
//and C[i-1] became C[-1] -> out of bounds. fixed with j <= i (can't choose more items than you have),
//so the inner loop doesn't run at all when i = 0.

//code:
class Solution {
public:
   const int MOD = 1e9 + 7;
   vector<vector<long long>> C;

   void buildC(int n)
   {
    C.assign(n+1, vector<long long>(n+1,0));

    for(int i=0;i<n;i++)
    {
        C[i][0] = 1;

        for(int j=1;j<=i;j++)
        {
            C[i][j] = (C[i-1][j-1] + C[i-1][j]) % MOD;
        }
    }
   }

    long long ways(vector<int>& nums)
    {
        if(nums.size()<=2)
         return 1;

        int root = nums[0];

        vector<int> left, right;

        for(int i=1;i<nums.size();i++)
        {
            if(nums[i] < root)
             left.push_back(nums[i]);

            else
             right.push_back(nums[i]);
        }

        long long L = ways(left);
        long long R = ways(right);

        return (C[nums.size()-1][left.size()] * L % MOD * R % MOD);
    }

    int numOfWays(vector<int>& nums) {

        buildC(nums.size());

        return (ways(nums) - 1 + MOD) % MOD;
    }
};

//TC: O(n^2) -> building the C table is O(n^2), and the recursion splits arrays at each level
//(O(n^2) in the worst case for a skewed tree, like [1,2,3,...]).
//SC: O(n^2) -> the C table.
