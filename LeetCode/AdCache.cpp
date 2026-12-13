#include <cassert>
#include <iostream>

/*
 *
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
*/

// 여기에 AdCache 클래스 구현
// 시그니처:
//   AdCache(int capacity)
//   void put(int campaign_id, int bid_price, int current_time, int ttl)
//   int get(int campaign_id, int current_time)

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
