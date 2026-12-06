// 692. Top K Frequent Words

// Given an array of strings words and an integer k, return the k most frequent strings.
// Return the answer sorted by the frequency from highest to lowest. Sort the words with the same frequency by their lexicographical order.

 

// Example 1:
// Input: words = ["i","love","leetcode","i","love","coding"], k = 2
// Output: ["i","love"]
// Explanation: "i" and "love" are the two most frequent words.
// Note that "i" comes before "love" due to a lower alphabetical order.

// Example 2:
// Input: words = ["the","day","is","sunny","the","the","the","sunny","is","is"], k = 4
// Output: ["the","is","sunny","day"]
// Explanation: "the", "is", "sunny" and "day" are the four most frequent words, with the number of occurrence being 4, 3, 2 and 1 respectively.

//Solution: First create a map and store the string and its frequency in it.
// use a heap and write a comparator that puts the one with lower frequency on top and if 
//same frequency then the one alphabateically later is on top

//NOTE: for Heap the comparator works like "if comp(a,b) == true then a goes lower to b"
//so we write:
 struct Cmp {
    bool operator()(const pair<int,string>& a, const pair<int,string>& b) const {
        if (a.first == b.first)
            return a.second < b.second;

        return a.first > b.first;        
    }
}

//so if a.first is more it goes lower and a.second is less it goes lower

//code:
class Solution {
public:
    struct Cmp {
    bool operator()(const pair<int,string>& a, const pair<int,string>& b) const {
        if (a.first == b.first)
            return a.second < b.second;

        return a.first > b.first;        
    }
};
    vector<string> topKFrequent(vector<string>& words, int k) {

        priority_queue<pair<int,string>, vector<pair<int,string>>, Cmp> pq;

        unordered_map<string,int> mp;

        for(auto& word:words)
        {
            if(mp.find(word) == mp.end())
             mp[word] = 1;

            else
             mp[word]++;
        }

       for (auto& [word, freq] : mp) {

               pq.push({freq, word});
              if (pq.size() > k) pq.pop();
        }

        vector<string> ans;

        while(!pq.empty())
        {
            ans.push_back(pq.top().second);
            pq.pop();
        }

        reverse(ans.begin(), ans.end()); //we reverse here to get lexographically correct order.
        
        return ans;
    }
};

//TC-> O(n) -> for map storing traversal + O(u*logk) u- no. of unique strings in map
//TC -> O(n + u*logk)
//SC -> O(u)