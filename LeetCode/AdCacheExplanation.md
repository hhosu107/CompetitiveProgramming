`cache_map`의 value type만 `list<Ad>::iterator`로 변경하고, 기존 `Ad` 구조체와 `priority_queue<Ad>` 선언은 그대로 유지했어.

이제 `get()`과 리스트에서의 삭제, MRU 승격 모두 평균 $O(1)$에 처리할 수 있어.

## 1. 수정된 코드

```cpp
class AdCache {
public:
  int capacity;
  list<Ad> lru_cache;  // frontmost is least recently used
  unordered_map<int, list<Ad>::iterator> cache_map;
  priority_queue<Ad> cache_expire;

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
```

`std::prev()`를 사용하므로 기존 헤더에 다음을 추가해 줘.

```cpp
#include <iterator>
```

## 2. 핵심 변경점

### ① 삽입 시 iterator 저장

```cpp
lru_cache.push_back(ad);
cache_map[campaign_id] = prev(lru_cache.end());
```

`end()`는 마지막 원소의 다음 위치를 가리키므로 `prev()`를 통해 방금 삽입한 원소의 iterator를 가져와.

현재 자료구조의 관계는 다음과 같아.

```mermaid
flowchart TD
    subgraph Map["unordered_map"]
        M1["101"]
        M2["102"]
        M3["103"]
    end

    subgraph List["list&lt;Ad&gt;"]
        direction LR
        A["101 / LRU"] <--> B["102"] <--> C["103 / MRU"]
    end

    M1 --> A
    M2 --> B
    M3 --> C
```

### ② 조회 시 이중 역참조

```cpp
auto it = cache_map.find(campaign_id);
```

여기서 각각의 타입을 구분하면 이해하기 쉬워.

| 표현식 | 타입 |
|---|---|
| `it` | `unordered_map<int, list<Ad>::iterator>::iterator` |
| `it->first` | `const int` |
| `it->second` | `list<Ad>::iterator` |
| `*(it->second)` | `Ad&` |
| `it->second->bid_price` | `int` |
| `it->second->expire_time` | `int` |

### ③ MRU 승격 시 iterator 유효성 유지

```cpp
lru_cache.splice(lru_cache.end(), lru_cache, it->second);
```

여기서 중요한 점은 **`std::list::splice()`는 이동한 원소의 iterator를 무효화하지 않는다**는 거야.

따라서 다음과 같은 Map 갱신이 필요 없어.

```cpp
// 불필요한 연산
cache_map[campaign_id] = prev(lru_cache.end());
```

이게 LRU Cache를 구현할 때 `std::list`를 사용하는 핵심 이유 중 하나야.

## 3. 시간 복잡도 비교

$N$은 캐시 크기, $H$는 Heap 크기, $K$는 한 번의 만료 정리에서 pop하는 항목 수야.

| 연산 | 기존 구현 | 수정된 구현 |
|---|---:|---:|
| Map 조회 | $O(1)$ | $O(1)$ |
| MRU 승격 (탐색 포함) | $O(N)$ | **$O(1)$** |
| LRU 삭제 | $O(N)$ | **$O(1)$** |
| 임의 캠페인 삭제 | $O(N)$ | **$O(1)$** |
| `get()` | $O(N)$ | **$O(1)$** |
| `put()` 기존 키 갱신 | $O(N+\log H)$ | **$O(\log H)$** |
| `put()` 만료 정리 포함 | $O((K+1)(N+\log H))$ | **$O((K+1)\log H)$** |
| 공간 복잡도 | $O(N+H)$ | $O(N+H)$ |

해시 테이블은 평균 시간 기준이고, 각 Heap entry는 최대 한 번만 pop되므로 `put()`은 상각 $O(\log H)$로 설명할 수 있어.

## 4. 면접용 2줄 브리핑

> 캠페인마다 TTL이 달라 LRU 순서와 만료 순서가 일치하지 않으므로, 만료된 캠페인을 우선 제거하기 위해 Min-Heap을 보조 인덱스로 사용했습니다.
> Hash Map에 List iterator를 저장하여 조회와 MRU 승격은 평균 O(1), 삽입은 상각 O(log H)에 처리하며, TTL 갱신으로 발생하는 오래된 Heap entry는 Lazy Deletion으로 처리했습니다.

한 가지 남은 설계상의 단점은 **반복적인 TTL 갱신으로 Heap 크기 $H$가 capacity를 초과하여 계속 커질 수 있다는 것**이야. 면접에서 공간 복잡도까지 엄격하게 $O(N)$으로 제한하라는 요구가 추가된다면 `priority_queue` 대신 `set`을 사용하는 방식으로 확장하면 돼.
