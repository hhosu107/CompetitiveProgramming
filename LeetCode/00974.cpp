#include<vector>
#include<unordered_map>
class Solution {
public:
    int subarraysDivByK(std::vector<int>& nums, int k) {
      std::unordered_map<int, int> partial_sum;
      partial_sum[0] = 1;
      int curr_sum = 0;
      int count = 0;
      for (int n: nums) {
        curr_sum += n;
        count += partial_sum[((curr_sum % k) + k) % k];
        partial_sum[((curr_sum % k) + k) % k] += 1;
      }
      return count;
    }
};
