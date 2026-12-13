#include <cassert>
#include <iostream>
#include <deque>
#include<unordered_map>
using namespace std;

// 여기에 BudgetLimiter 클래스 구현
/*
 *
문제 2. BudgetLimiter — 슬라이딩 윈도우 기반 캠페인 예산 제한기 (목표 30분)
RTB Bidder에서 특정 시간 윈도우(window_sec) 동안 캠페인별 지출 상한선(max_budget)을 넘지 않도록 실시간으로 입찰을 허용/거절하는 모듈을 구현해 봐!
BudgetLimiter(int window_sec): 슬라이딩 윈도우 크기(초) 초기화 ($1 \le \text{window\_sec} \le 3600$)
void setBudget(int campaign_id, long long max_budget): 캠페인의 윈도우당 최대 허용 예산 설정(또는 갱신)
bool allowBid(int campaign_id, long long bid_amount, int current_time):current_time은 단조 증가(비감소)로 들어옴.
유효 윈도우 범위는 (current_time - window_sec, current_time] (즉, t <= current_time - window_sec인 과거 지출은 만료되어 합계에서 제외).
현재 유효 지출 합계 + bid_amount가 max_budget 이하이면 지출을 기록하고 true 반환, 초과하거나 등록되지 않은 캠페인이면 기록하지 않고 false 반환.
목표 복잡도: allowBid 분할 상환 $O(1)$
 */

/*
BudgetLimiter — 실시간 슬라이딩 윈도우 (Sliding Window):
current_time이 계속 앞으로만 흐르고, 오직 최근 window_sec 구간의 합계만 중요해.
그래서 캠페인마다 deque<pair<int, long long>> + 누적합 curr_sum을 두고,
맨 앞(front)에서 만료된 지출만 쏙쏙 pop_front하며 빼주면 분할 상환 $O(1)$로 끝나는 거지!
(이게 바로 실시간 RTB Bidder의 Rate Limiter / Budget Pacing 패턴!)
*/
struct Campaign {
  deque<pair<int, long long>> spends;
  long long curr_sum;
  long long max_budget;
};

class BudgetLimiter {
  public:
    int window_sec;
    unordered_map<int, Campaign> campaigns;
    BudgetLimiter(int window_sec): window_sec(window_sec) {}
    void setBudget(int campaign_id, long long max_budget) {
      if (campaigns.find(campaign_id) == campaigns.end()) {
        campaigns[campaign_id] = Campaign(deque<pair<int, long long>>(), 0L, max_budget);
      } else {
        campaigns[campaign_id].max_budget = max_budget;
      }
    }
    bool allowBid(int campaign_id, long long bid_amount, int current_time) {
      if (campaigns.find(campaign_id) == campaigns.end()) {
        return false;
      }
      auto& campaign = campaigns[campaign_id];
      while (campaign.spends.size() > 0) {
        if (window_sec + campaign.spends.front().first <= current_time) {
          pair<int, long long> bid = campaign.spends.front();
          campaign.spends.pop_front();
          campaign.curr_sum -= bid.second;
        } else {
          break;
        }
      }
      if (campaign.curr_sum + bid_amount <= campaign.max_budget) {
        campaign.curr_sum += bid_amount;
        campaign.spends.push_back({current_time, bid_amount});
        return true;
      }
      return false;
    }
  private:
};

int main() {
    // 1. 기본 샘플 테스트 케이스
    BudgetLimiter limiter(10); // 최근 10초 윈도우: (current_time - 10, current_time]
    limiter.setBudget(1, 1000);

    assert(limiter.allowBid(1, 600, 1) == true);   // 누적 600
    assert(limiter.allowBid(1, 500, 5) == false);  // 600 + 500 > 1000 (기록 X)
    assert(limiter.allowBid(1, 400, 8) == true);   // 누적 1000
    assert(limiter.allowBid(1, 600, 11) == true);  // t=1(600) 만료 -> 400 + 600 <= 1000
    assert(limiter.allowBid(1, 100, 11) == false); // 1000 + 100 > 1000

    // 2. 엣지 케이스: 미등록 캠페인
    assert(limiter.allowBid(999, 100, 12) == false);

    // 3. 엣지 케이스: 경계값 만료 (t=8은 t=18 시점에 8 <= 18-10 이므로 만료)
    assert(limiter.allowBid(1, 400, 18) == true);  // t=8(400) 만료 -> 600 + 400 <= 1000

    // 4. 엣지 케이스: 예산 동적 갱신 (증액 / 감액)
    limiter.setBudget(1, 1500);
    assert(limiter.allowBid(1, 500, 19) == true);  // 누적 1500 <= 1500

    limiter.setBudget(1, 800);
    assert(limiter.allowBid(1, 1, 20) == false);   // 현재 누적 1500 > 800

    std::cout << "All BudgetLimiter test cases passed!" << std::endl;
    return 0;
}
