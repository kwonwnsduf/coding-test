#include <vector>
#include <queue>
#include <cmath>     // abs
#include <algorithm> // min

using namespace std;

// v1에서 시작해 (cut1, cut2) 전선을 지나지 않고 갈 수 있는 송전탑 개수 세기
int bfs(int start, int cut1, int cut2, int n, const vector<vector<int>>& graph) {
    vector<bool> visited(n + 1, false);
    queue<int> q;

    q.push(start);
    visited[start] = true;
    int count = 1;

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        for (int next : graph[cur]) {
            // 끊은 전선인 경우 양방향 모두 건너뛰기
            if ((cur == cut1 && next == cut2) || (cur == cut2 && next == cut1)) {
                continue;
            }
            if (!visited[next]) {
                visited[next] = true;
                q.push(next);
                count++;
            }
        }
    }

    return count;
}

int solution(int n, vector<vector<int>> wires) {
    // 1. 인접 리스트 생성 (송전탑 번호가 1부터 시작하므로 크기 n + 1)
    vector<vector<int>> graph(n + 1);
    for (const auto& wire : wires) {
        int a = wire[0];
        int b = wire[1];
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    int answer = n;

    // 2. 전선을 하나씩 끊었다고 가정하고 BFS로 한쪽 개수 계산
    for (const auto& wire : wires) {
        int v1 = wire[0];
        int v2 = wire[1];

        int cnt = bfs(v1, v1, v2, n, graph);
        int diff = abs(cnt - (n - cnt));
        answer = min(answer, diff);
    }

    return answer;
}
