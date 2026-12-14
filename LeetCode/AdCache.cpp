#include <cassert>
#include <iostream>
#include <list>
#include <unordered_map>
#include <queue>
using namespace std;
/*
 *
문제 1. AdCache — TTL 기반 실시간 광고 캠페인 LRU 캐시 (목표 30분)
가이드 4번 섹션에 넣어둔 그 실전 변형 문제야!
AdCache(int capacity): 최대 capacity개 유지 ($1 \le \text{capacity} \le 10^4$)
void put(int campaign_id, int bid_price, int current_time, int ttl):
expire_time = current_time + ttl로 저장/갱신하고 MRU로 승격.
용량 초과 시: 만료된 항목(expire_time <= current_time)을 우선 정리하고, 그래도 초과면 LRU 제거.
int get(int campaign_id, int current_time):
존재하고 유효(expire_time > current_time)하면 MRU 승격 후 bid_price 반환.
없거나 만료(expire_time <= current_time)됐으면 즉시 삭제(Lazy Expiration) 후 -1 반환.
체크포인트 (1797번과의 결정적 차이!): 이번엔 ttl이 캠페인마다 다르게 들어와!
list 순서랑 expire_time 순서가 다를 수 있으니까,
① O(1)을 지키며 Tail(LRU) 만료 여부만 먼저 볼지,
② O(log N) Min-Heap/Set 보조 인덱스로 엄밀하게 만료부터 털지
설계 선택과 트레이드오프를 구두 브리핑 2줄로 꼭 같이 적어줘~
♪엣지 케이스 확인: 기존 키 재삽입 시 ttl 연장, ttl == 0이면 생성 즉시 만료 처리.

구현 전 설계 선택 포인트 (1가지만 먼저 정하고 들어가기)
캠페인마다 ttl이 다르게 들어오기 때문에 리스트 순서(LRU) ≠ 만료 시각 순서(TTL)인 경우가 생겨.
용량 초과(put) 시 만료 항목을 정리하는 방식은 둘 중 하나를 선택해서 구현하고,
왜 그걸 골랐는지 2줄 브리핑에 같이 적어줘.
엄격한 $O(1)$ 방식 (list + unordered_map):
put 시 용량이 찼으면 Tail(LRU)이 만료됐는지 먼저 확인하고, 아니면 그냥 LRU를 축출.
장점: get/put 모두 엄격한 $O(1)$ (초저지연 Bidder에 유리).
단점: 리스트 중간에 숨어 있는 만료 항목을 놓치고 유효한 LRU를 먼저 뺄 수 있음.
엄격한 만료 우선 방식 (list + unordered_map + set/priority_queue):
{expire_time, campaign_id} 보조 인덱스를 두고, 용량 초과 시
expire_time <= current_time인 항목을 전부(또는 하나) 먼저 제거한 뒤 여전히 초과면 LRU 축출.
장점: 유효한 캠페인이 만료된 캠페인 때문에 밀려나는 일을 방지.
단점: put 및 만료 정리에 $O(\log N)$ 비용 발생.

선택: 2번.
*/

// 여기에 AdCache 클래스 구현
// 시그니처:
//   AdCache(int capacity)
//   void put(int campaign_id, int bid_price, int current_time, int ttl)
//   int get(int campaign_id, int current_time)

struct Ad {
  int campaign_id = 0;
  int bid_price = 0;
  int expire_time = 0;

  bool operator<(const Ad& other) const {
    if (this->expire_time == other.expire_time)
      return this->campaign_id < other.campaign_id;
    return this->expire_time < other.expire_time;
  }
};

class AdCache {
public:
  int capacity;
  list<Ad> lru_cache;  // frontmost is least recently used
  unordered_map<int, list<Ad>::iterator> cache_map;  // O(1) pointer
  priority_queue<Ad> cache_expire;  // excluding expired ad
  explicit AdCache(int capacity): capacity(capacity) {}
 void put(int campaign_id, int bid_price, int current_time, int ttl) {
    // 1. 기존 캠페인이 존재하면 삭제
    if (cache_map.count(campaign_id)) {
      remove(campaign_id);
    }

    // 2. ttl == 0이면 즉시 만료
    if (ttl == 0) {
      return;
    }

    // 3. 용량이 가득 찼으면 만료 캠페인 우선 제거
    if (cache_map.size() >= capacity) {
      removeExpired(current_time);
    }

    // 4. 여전히 용량이 가득 찼으면 LRU 제거
    if (cache_map.size() >= capacity) {
      remove(lru_cache.front().campaign_id);
    }

    // 5. 새로운 캠페인 삽입 및 MRU 승격
    Ad ad{campaign_id, bid_price, current_time + ttl};

    lru_cache.push_back(ad);
    cache_map[campaign_id] = prev(lru_cache.end());

    // Max-Heap을 Min-Heap처럼 사용
    cache_expire.push({campaign_id, bid_price, -ad.expire_time});
  }

  int get(int campaign_id, int current_time) {
    // 1. 존재 여부 확인
    auto it = cache_map.find(campaign_id);
    if (it == cache_map.end()) {
      return -1;
    }

    // 2. Lazy Expiration
    if (it->second->expire_time <= current_time) {
      remove(campaign_id);
      return -1;
    }

    // 3. MRU 승격
    lru_cache.splice(lru_cache.end(), lru_cache, it->second);

    return it->second->bid_price;
  }
private:
  void remove(int campaign_id) {
    auto it = cache_map.find(campaign_id);
    if (it == cache_map.end()) {
      return;
    }

    lru_cache.erase(it->second);
    cache_map.erase(it);
  }

  void removeExpired(int current_time) {
    while (!cache_expire.empty()) {
      Ad ad = cache_expire.top();
      int expire_time = -ad.expire_time;

      if (expire_time > current_time) {
        break;
      }

      cache_expire.pop();

      auto it = cache_map.find(ad.campaign_id);

      // 이미 삭제된 캠페인
      if (it == cache_map.end()) {
        continue;
      }

      // TTL 갱신 이전의 오래된 Heap entry
      if (it->second->expire_time != expire_time) {
        continue;
      }

      remove(ad.campaign_id);
    }
  }
};

int main() {
    // 1. 기본 LRU 동작 및 TTL 만료 검증
    {
        AdCache cache(2);
        cache.put(101, 500, 10, 20); // expire: 30, [101]
        cache.put(102, 700, 12, 10); // expire: 22, [102, 101]
        assert(cache.get(101, 15) == 500); // 101 MRU -> [101, 102]
        assert(cache.get(102, 22) == -1);  // 22 <= 22 만료 삭제 -> [101]

        cache.put(103, 900, 25, 30); // expire: 55, [103, 101]
        assert(cache.get(101, 26) == 500); // 101 MRU -> [101, 103]

        cache.put(104, 400, 27, 15); // 용량 초과 -> LRU 103 제거, [104, 101]
        assert(cache.get(103, 28) == -1);
        assert(cache.get(101, 30) == -1);  // 30 <= 30 만료
    }

    // 2. 기존 키 갱신(TTL 재설정) 및 ttl == 0 엣지 케이스
    {
        AdCache cache(2);
        cache.put(101, 500, 0, 5);   // expire: 5
        cache.put(101, 650, 4, 10);  // 갱신 -> bid: 650, expire: 14
        assert(cache.get(101, 6) == 650);

        cache.put(102, 300, 7, 0);   // ttl=0 -> 생성 즉시 만료 (expire: 7)
        assert(cache.get(102, 7) == -1);
    }

    // 3. 가변 TTL: MRU가 먼저 만료되고 LRU는 아직 유효한 경우 (2번 O(log N) 설계 선택 시에만 주석 해제)
    /*
    {
        AdCache cache(2);
        cache.put(1, 100, 0, 100);   // expire: 100 (LRU)
        cache.put(2, 200, 1, 5);     // expire: 6   (MRU)
        cache.put(3, 300, 10, 50);   // t=10: 2는 이미 만료, 1은 유효 -> 2를 먼저 제거해야 함
        assert(cache.get(1, 10) == 100);
        assert(cache.get(2, 10) == -1);
        assert(cache.get(3, 10) == 300);
    }
    */

    std::cout << "All AdCache test cases passed!" << std::endl;
    return 0;
}
