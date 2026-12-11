#include<unordered_map>
#include<queue>
#include<algorithm>
#include<string>
using namespace std;
/*
 * For struct, write this:
```cpp
struct a{
    int start;
    int end;
    int value;
};

bool operator<(a t, a u){
    return t.value < u.value;
}
```

When the operator is implemented that the left is smaller than the right,
then the pq pops the largest element.
To pop the smallest element first, make the right one is smaller.
*/
struct Compare {
    bool operator()(const pair<int, string>& a, const pair<int, string>& b) {
        if (a.first == b.first) {
            return a.second < b.second; // first가 같으면 second 기준 오름차순(사전순 앞선 것이 top)
        }
        return a.first > b.first; // first 기준 내림차순(큰 값이 top)
    }
};
class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        unordered_map<string, int> frequency;
        for(auto n: words) {
            if (frequency.find(n) == frequency.end()) {
                frequency[n] = 1;
            } else frequency[n]++;
        }
        priority_queue<pair<int, string>, vector<pair<int, string>>, Compare> pq;
        int pq_size = 0;
        for(auto map_el: frequency) {
            pq.push(make_pair(map_el.second, map_el.first));
            pq_size++;
            if (pq_size > k) {
                pq.pop();
                pq_size--;
            }
        }
        vector<string> result(min(pq_size, k), string());
        for(int i=0; i<min(pq_size, k); i++) {
            auto el = pq.top();
            pq.pop();
            result[i] = el.second;
        }
        reverse(result.begin(), result.end());
        return result;
    }
};
