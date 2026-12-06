// 973. K Closest Points to Origin

// Given an array of points where points[i] = [xi, yi] represents a point on the X-Y plane and an integer k, return the k closest points to the origin (0, 0).
// The distance between two points on the X-Y plane is the Euclidean distance (i.e., √(x1 - x2)2 + (y1 - y2)2).
// You may return the answer in any order. The answer is guaranteed to be unique (except for the order that it is in).

 

// Example 1:
// Input: points = [[1,3],[-2,2]], k = 1
// Output: [[-2,2]]
// Explanation:
// The distance between (1, 3) and the origin is sqrt(10).
// The distance between (-2, 2) and the origin is sqrt(8).
// Since sqrt(8) < sqrt(10), (-2, 2) is closer to the origin.
// We only want the closest k = 1 points from the origin, so the answer is just [[-2,2]].

// Example 2:
// Input: points = [[3,3],[5,-1],[-2,4]], k = 2
// Output: [[3,3],[-2,4]]
// Explanation: The answer [[-2,4],[3,3]] would also be accepted.

//Solution: we have to find k-closest points to origin, so we can find the distance of x and y
//from origin and put them in max heap of size k, basically remove top elements when size exceeds "k"
//this way the top elements will keep getting removed and we will endup with top k elements closest to origin.
//ONE IMPORTANT NOTE: when calculating distance you dont have to find sqrt of the sum because even the squared sum is enough to know which one is greater/smaller

class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {

       priority_queue<pair<int, vector<int>>> pq;

        for(auto &point: points)
        {
            int p1 = point[0];
            int p2 = point[1];

            int dist1 = (p1)* (p1);
            int dist2 = (p2)*(p2);

            int dist = dist1+dist2;

            pq.push({dist,point});

            if(pq.size()>k)
             pq.pop();
        }

       
       vector<vector<int>> res;
        while(k>0)
        {
            res.push_back(pq.top().second);

            k--;
            pq.pop();
        }
        
        return res;
    }
};
//TC -> O(n*logk) {k*logk from while loop but its smaller so...}
//SC -> O(k)