#include <string>
#include <unordered_map>
#include <queue>
#include <utility>

using namespace std;

class Solution {
public:
  string reorganizeString(string s) {
    unordered_map<char, int> freq;
    priority_queue<pair<int, char>> pq;

    // 1. 문자별 빈도 계산
    for (char c : s) {
      freq[c]++;
    }

    // 2. Max-Heap 구성
    for (const auto& [c, count] : freq) {
      pq.push({count, c});
    }

    string result;
    result.reserve(s.size());

    pair<int, char> prev = {0, '\0'};

    // 3. 빈도가 가장 높은 문자부터 배치
    while (!pq.empty()) {
      auto [count, c] = pq.top();
      pq.pop();

      result.push_back(c);
      count--;

      // 4. 직전 문자의 쿨다운 해제
      if (prev.first > 0) {
        pq.push(prev);
      }

      // 5. 현재 문자를 다음 선택에서 제외
      prev = {count, c};
    }

    // 6. 모든 문자를 사용했는지 확인
    return result.size() == s.size() ? result : "";
  }
};
