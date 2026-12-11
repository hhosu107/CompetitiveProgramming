#include<unordered_map>
#include<queue>
#include<algorithm>
using namespace std;
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> frequency;
        for(auto n: nums) {
            if (frequency.find(n) == frequency.end()) {
                frequency[n] = 1;
            } else frequency[n]++;
        }
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        int pq_size = 0;
        for(auto map_el: frequency) {
            pq.push(make_pair(map_el.second, map_el.first));
            pq_size++;
            if (pq_size > k) {
                pq.pop();
                pq_size--;
            }
        }
        vector<int> result(min(pq_size, k), 0);
        for(int i=0; i<min(pq_size, k); i++) {
            auto el = pq.top();
            pq.pop();
            result[i] = el.second;
        }
        return result;
    }
};
