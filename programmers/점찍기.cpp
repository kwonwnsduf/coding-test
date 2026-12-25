#include <cmath>

using namespace std;

long long solution(int k, int d) {
    long long answer = 0;
    long long D = d;
    long long K = k;

    for (long long b = 0; b * K <= D; b++) {
        long long max_a = (long long)sqrt(D * D - (b * K) * (b * K)) / K;
        answer += max_a + 1;
    }

    return answer;
}
