#include <vector>

using namespace std;

int maxDiff = 0;          // 최대 점수 차이
vector<int> answer = {-1}; // 최종 정답 배열

// 점수 차이가 같을 때, 가장 낮은 점수를 더 많이 맞혔는지 비교하는 함수
bool isBetter(const vector<int>& ryan, const vector<int>& best) {
    // 0점(인덱스 10)부터 10점(인덱스 0)까지 거꾸로 비교
    for (int i = 10; i >= 0; --i) {
        if (ryan[i] != best[i]) {
            return ryan[i] > best[i];
        }
    }
    return false;
}

// 현재 배치로 점수 차이를 계산하는 함수
void checkScore(const vector<int>& ryan, const vector<int>& apeach) {
    int ryanScore = 0;
    int apeachScore = 0;

    for (int i = 0; i < 11; ++i) {
        if (ryan[i] == 0 && apeach[i] == 0) continue;

        if (ryan[i] > apeach[i]) {
            ryanScore += (10 - i);
        } else {
            apeachScore += (10 - i);
        }
    }

    int diff = ryanScore - apeachScore;
    if (diff > 0) { // 라이언이 이긴 경우만 고려
        if (diff > maxDiff) {
            maxDiff = diff;
            answer = ryan;
        } else if (diff == maxDiff && isBetter(ryan, answer)) {
            answer = ryan;
        }
    }
}

void dfs(int idx, int leftArrows, vector<int>& ryan, const vector<int>& apeach) {
    // 종료 조건: 0점 칸(인덱스 10)까지 도달했거나 화살을 다 쓴 경우
    if (idx == 10 || leftArrows == 0) {
        ryan[10] += leftArrows; // 남은 화살은 전부 0점에 몰아주기
        checkScore(ryan, apeach);
        ryan[10] -= leftArrows; // 백트래킹(원상 복구)
        return;
    }

    // 선택 1: 현재 점수(idx)를 이기는 경우 (남은 화살이 충분할 때만)
    int need = apeach[idx] + 1;
    if (leftArrows >= need) {
        ryan[idx] = need;
        dfs(idx + 1, leftArrows - need, ryan, apeach);
        ryan[idx] = 0; // 백트래킹(원상 복구)
    }

    // 선택 2: 현재 점수(idx)를 포기하는 경우 (0발 쏘기)
    dfs(idx + 1, leftArrows, ryan, apeach);
}

vector<int> solution(int n, vector<int> info) {
    vector<int> ryan(11, 0);
    maxDiff = 0;
    answer = {-1};

    dfs(0, n, ryan, info);

    return answer;
}
