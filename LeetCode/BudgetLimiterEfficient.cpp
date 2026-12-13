#include <cassert>
#include <deque>
#include <iostream>
#include <unordered_map>
using namespace std;

struct Campaign {
    deque<pair<int, long long>> spends;
    // [수정 1] 멤버 기본값 명시 (C++17 호환성 & 초기화 단순화)
    // 이유: 기존 Campaign(deque<...>(), 0L, max_budget) 같은 괄호 기반 aggregate 초기화는
    // C++20부터 지원되어 C++17 코테 환경에서 컴파일 에러가 발생할 수 있음.
    long long curr_sum = 0;
    long long max_budget = 0;
};

class BudgetLimiter {
public:
    int window_sec;
    unordered_map<int, Campaign> campaigns;

    explicit BudgetLimiter(int window_sec) : window_sec(window_sec) {}

    void setBudget(int campaign_id, long long max_budget) {
        // [수정 2] find() + 대입 분기 제거 -> operator[] 한 줄로 단순화
        // 이유: [수정 1]로 기본 생성 시 curr_sum=0, spends={}가 보장되므로,
        // 키가 없으면 기본 생성 후 max_budget 설정, 있으면 갱신이 해시 탐색 1회로 끝남.
        campaigns[campaign_id].max_budget = max_budget;
    }

    bool allowBid(int campaign_id, long long bid_amount, int current_time) {
        // [수정 3] 해시맵 중복 조회 제거
        // 이유: 기존 코드는 find()로 존재 확인 후 campaigns[campaign_id]로 해시를 2번 탐색함.
        // iterator를 바로 받아 참조로 꺼내면 해시 탐색 1회로 단축됨.
        auto it = campaigns.find(campaign_id);
        if (it == campaigns.end()) {
            return false;
        }
        auto& campaign = it->second;

        // [수정 4] int 덧셈 오버플로우 방어 & 루프 조건 간결화
        // 이유: current_time이 큰 Unix timestamp일 때 (int + int)가 오버플로우 날 수 있으므로
        // long long으로 승격해 안전하게 비교.
        while (!campaign.spends.empty() &&
               static_cast<long long>(campaign.spends.front().first) + window_sec <= current_time) {
            campaign.curr_sum -= campaign.spends.front().second;
            campaign.spends.pop_front();
        }

        if (campaign.curr_sum + bid_amount <= campaign.max_budget) {
            campaign.curr_sum += bid_amount;

            // [수정 5] 동일 초(current_time) 지출 합산 (Coalescing)
            // 이유: 고QPS 환경에서 같은 초에 수만 건이 들어와도 deque 노드를 1개로 병합.
            // -> 캠페인당 deque 크기가 최대 window_sec(3600)으로 엄격히 제한되어
            //    공간 복잡도가 O(Q)에서 O(캠페인 수 * window_sec)로 줄고,
            //    만료 시점의 Tail Latency(p99) 스파이크를 방지함.
            if (!campaign.spends.empty() && campaign.spends.back().first == current_time) {
                campaign.spends.back().second += bid_amount;
            } else {
                campaign.spends.push_back({current_time, bid_amount});
            }
            return true;
        }
        return false;
    }
};
