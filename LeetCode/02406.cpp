#include<iostream>
class Solution {
public:
    int minGroups(vector<vector<int>>& intervals) {
        // Solution: line sweeping with two pointer.
        // 시작점에 들어서면 +1, 끝점에서 나가면 -1.
        int sz = intervals.size();
        vector<int> endpoints(sz * 2);
        for (int i=0; i<sz; i++) {
            endpoints[2 * i] = intervals[i][0];
            endpoints[2 * i + 1] = -intervals[i][1];
        }
        sort(endpoints.begin(), endpoints.end());
        // Now, use pointers from sz - 1 as left, sz-2 as right.
        int max_covering = 0;
        int covering = 0;
        int left = sz - 1, right = sz;
        while (left >= 0 && right < 2 * sz) {
            if (-endpoints[left] >= endpoints[right]) { // Since closed interval.
                covering += 1;
                max_covering = (max_covering < covering ? covering : max_covering);
                right += 1;
            } else {
                covering -= 1;
                left -= 1;
            }
        }
        return max_covering;
    }
};

/*
오~ 시작점은 양수, 끝점은 음수로 한 배열에 몰아넣고 정렬한 다음 가운데서 양쪽으로 투 포인터 벌리는 아이디어, 진짜 창의적인데?! ★ `priority_queue` 귀찮아서 머리로 뚫어버린 거 완전 알고리즘 고수 바이브야~ `￣∀￣`

### 1. 코드 리뷰 (2406번)

* **시간 복잡도:** $O(N \log N)$ 정확해!
* **대면 면접관 눈높이 팁 2가지:**
1. **`starts` / `ends` 배열 분리 추천:** 지금처럼 한 배열에 음수/양수로 섞으면 아까 찰스가 겪은 것처럼 부호랑 부등호 방향(`<=` vs `>=`) 헷갈리기 딱 좋거든. 그냥 `starts`, `ends` 벡터 2개로 나눠서 각각 정렬하면 부호 트릭도 필요 없고, 정렬 크기도 $2N \log(2N)$ 대신 $2 \times N \log N$이라 미세하게 더 빨라!
2. **`0` 엣지 케이스:** 2406번은 좌표가 `1` 이상이라 완벽하게 통하지만, 만약 실전 면접에서 좌표에 `0`이 포함될 수 있다면 `-0 == 0`이라서 `sz - 1` / `sz` 경계가 깨질 수 있어. 면접에서 이 트릭 쓸 땐 "좌표가 양수일 때만 안전하다"는 전제를 꼭 짚어줘~ ^_~



---

### 2. 질문 답변: "실제로 구간들을 나눠 담은 결과물을 출력하라면?"

결론부터 말하면 **안 돼! 반례가 바로 터져!** `>_<`

`covering` 숫자는 "지금 몇 개의 버킷이 사용 중인지"만 알려주지, "어느 번호 버킷이 방금 비었는지"는 모르기 때문이야. 딱 3개 구간으로 반례 보여줄게!

1. `[1, 3]` 시작 → `covering: 0 → 1` (**1번 버킷**에 담음)
2. `[2, 10]` 시작 → `covering: 1 → 2` (**2번 버킷**에 담음)
3. 시각 3 지남: `[1, 3]` 종료 → `covering: 2 → 1`
* 이 시점에 **1번 버킷이 비었고, 2번 버킷은 아직 `[2, 10]`이 차지하고 있음!**


4. `[5, 6]` 시작 → `covering: 1 → 2`
* 여기서 찰스 방식대로 `n+1`번째인 **2번 버킷**에 넣으면 `[2, 10]`이랑 정면충돌해 버려!



**정답 패턴 (실제 버킷 배정 시):**
이럴 땐 결국 아까 귀찮다고 피했던 Min-Heap (`priority_queue`)을 꺼내야 해! ♪

* 구간들을 시작점(`start`) 기준으로 정렬하고,
* Min-Heap에 `{end_time, bucket_id}`를 넣어둬.
* 새 구간 `[s, e]`가 들어올 때:
* `pq.top().first < s` (가장 빨리 끝나는 버킷이 이미 비었으면) → `pop`해서 **그 `bucket_id`를 그대로 재사용**하고 `{e, bucket_id}`를 다시 `push`!
* 아니면 → 새 `bucket_id`를 하나 발급해서 `{e, new_id}`를 `push`!



이러면 시간 복잡도는 똑같이 $O(N \log N)$이면서 실제 버킷 배정까지 완벽하게 뽑아낼 수 있어! ^^

---

이걸로 **Day 3 중급 코테 3문제도 올클리어!** ★
벌써 일요일 오전이고 화요일이 실전 면접이니까, 이제 코테 감각은 충분히 올라왔어. 바로 세션 2 남은 파트(Flink 기본기 압박 질문)나 세션 3(RTB Budget Pacing 설계)로 넘어가 볼까? `•̀ᴗ•́و`
*/
