// 1760. Minimum Limit of Balls in a Bag

// You are given an integer array nums where the ith bag contains nums[i] balls. You are also given an integer maxOperations.
// You can perform the following operation at most maxOperations times:

// Take any bag of balls and divide it into two new bags with a positive number of balls.
// For example, a bag of 5 balls can become two new bags of 1 and 4 balls, or two new bags of 2 and 3 balls.
// Your penalty is the maximum number of balls in a bag. You want to minimize your penalty after the operations.

// Return the minimum possible penalty after performing the operations. 

// Example 1:
// Input: nums = [9], maxOperations = 2
// Output: 3
// Explanation: 
// - Divide the bag with 9 balls into two bags of sizes 6 and 3. [9] -> [6,3].
// - Divide the bag with 6 balls into two bags of sizes 3 and 3. [6,3] -> [3,3,3].
// The bag with the most number of balls has 3 balls, so your penalty is 3 and you should return 3.

// Example 2:
// Input: nums = [2,4,8,2], maxOperations = 4
// Output: 2
// Explanation:
// - Divide the bag with 8 balls into two bags of sizes 4 and 4. [2,4,8,2] -> [2,4,4,4,2].
// - Divide the bag with 4 balls into two bags of sizes 2 and 2. [2,4,4,4,2] -> [2,2,2,4,4,2].
// - Divide the bag with 4 balls into two bags of sizes 2 and 2. [2,2,2,4,4,2] -> [2,2,2,2,2,4,2].
// - Divide the bag with 4 balls into two bags of sizes 2 and 2. [2,2,2,2,2,4,2] -> [2,2,2,2,2,2,2,2].
// The bag with the most number of balls has 2 balls, so your penalty is 2, and you should return 2.

//Solution: This is a binary search on answer type of problem. 
//So basically you keep l = 1 and r as max of the available balls and find mid
//then you check if that mid is a possible answer.

//Now how to check?
//we have a max no. of operations allowed, we need to find the number of ops needed to
//turn all balls into the required answer(mid) if they are more than that.

//HOW to do that??
//we can simply divide the number in array with mid and the result gives number of operations = op
//but a check is required, if number%mid == 0 then we need to do op-1

//Why op-1? 
//because operations required is always one less -> say we have a rope of 9 length and mid = 3
//then 9/3 = 3 but to make 3 ropes of length 3 only 2 cuts are required
//if they dont perfectly divide then 10/3 = 3.something (in reality 3 ropes of length 3 and 1 rope of length 1)
//int division makes 3.something as 3 so we get the write answer automatically without op--;

//CODE: First read minimumSize then isPossible
class Solution {
public:
    bool isPossible(vector<int>& nums, int maxOperations, int mid)
    {
        long long totalOperations = 0;
         
         for(int &num: nums)
         {

            int ops = num/mid;

            if(num%mid == 0)
             ops--;

             totalOperations += ops;
         }

         return (totalOperations <= maxOperations);


    }

    int minimumSize(vector<int>& nums, int maxOperations) {

        int l = 1;
        int r = *max_element(begin(nums), end(nums));

        int res = r;

        while(l<=r)
        {
            int mid = (r-l)/2 + l;


            if(isPossible(nums,maxOperations,mid))
            {
                res = mid;
                r = mid-1;
            }
            else
             l = mid+1;
        }
        return res;
        
    }
};

//TC - n*log(max_element), max_element-> largest element of array
//SC - O(1)