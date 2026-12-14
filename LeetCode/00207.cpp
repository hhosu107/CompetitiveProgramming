#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
  bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    vector<vector<int>> graph(numCourses);
    vector<int> indegree(numCourses, 0);
    queue<int> q;

    // 1. 인접 리스트 및 진입 차수 구성
    for (const auto& prerequisite : prerequisites) {
      int course = prerequisite[0];
      int pre = prerequisite[1];

      graph[pre].push_back(course);
      indegree[course]++;
    }

    // 2. 선수 과목이 없는 강의부터 시작
    for (int i = 0; i < numCourses; ++i) {
      if (indegree[i] == 0) {
        q.push(i);
      }
    }

    int completed = 0;

    // 3. BFS 기반 위상 정렬
    while (!q.empty()) {
      int course = q.front();
      q.pop();

      completed++;

      // 4. 후속 강의의 선행 조건 해제
      for (int next : graph[course]) {
        indegree[next]--;

        if (indegree[next] == 0) {
          q.push(next);
        }
      }
    }

    // 5. 모든 강의를 처리했다면 사이클이 없음
    return completed == numCourses;
  }
};
