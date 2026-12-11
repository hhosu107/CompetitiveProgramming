class Solution {
public:
    int shipWithinDays(vector<int>& weights, int days) {
        // 최소 용량은 가장 무거운 짐의 무게, 최대 용량은 모든 짐의 합
        int left = *max_element(weights.begin(), weights.end());
        int right = accumulate(weights.begin(), weights.end(), 0);

        while (left < right) {
            int mid = left + (right - left) / 2;
            int curr_days = 1; // 첫날부터 시작
            int curr_bucket = 0;

            for (const auto& w : weights) {
                if (curr_bucket + w > mid) {
                    curr_days += 1;
                    curr_bucket = w;
                } else {
                    curr_bucket += w;
                }
            }

            if (curr_days > days) {
                left = mid + 1; // 일수가 초과되면 용량을 늘려야 함
            } else {
                right = mid;    // 조건을 만족하면 더 작은 용량 탐색
            }
        }

        return left;
    }
};
