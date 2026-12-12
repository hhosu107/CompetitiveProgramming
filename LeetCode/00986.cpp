class Solution {
public:
    vector<vector<int>> intervalIntersection(vector<vector<int>>& firstList, vector<vector<int>>& secondList) {
        // 두 구간 리스트를 twopointer 로 O(N+M)만에 훑어서 집합 뽑아내기.
        // 교집합 조건 max(start1, start2) <= min(end1, end2)일 때, 어느 쪽 포인터를 전진시킬지 불변식 명확히 잡기.

        vector<vector<int>> solution;
        int first_ptr = 0, second_ptr = 0;
        int first_size = firstList.size();
        int second_size = secondList.size();
        while (first_ptr < first_size && second_ptr < second_size) {
            if (max(firstList[first_ptr][0], secondList[second_ptr][0]) <= min(firstList[first_ptr][1], secondList[second_ptr][1])) {
                solution.push_back({max(firstList[first_ptr][0], secondList[second_ptr][0]), min(firstList[first_ptr][1], secondList[second_ptr][1])});
            }
            if (firstList[first_ptr][1] < secondList[second_ptr][1]) first_ptr += 1;
            else second_ptr += 1;
        }
        return solution;
    }
};
