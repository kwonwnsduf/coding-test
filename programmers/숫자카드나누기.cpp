#include <vector>
#include <algorithm>
#include <numeric> // C++17 이상 std::gcd 사용 가능

using namespace std;

// 유클리드 호제법을 이용한 최대공약수(GCD) 함수 (직접 구현)
int getGCD(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

// candidate가 arr의 모든 원소를 나눌 수 없는지 확인하는 함수
bool canDivideNone(int candidate, const vector<int>& arr) {
    for (int num : arr) {
        if (num % candidate == 0) {
            return false; // 하나라도 나누어떨어지면 조건 불만족
        }
    }
    return true;
}

int solution(vector<int> arrayA, vector<int> arrayB) {
    // 1. 각 배열의 최대공약수 구하기
    int gcdA = arrayA[0];
    for (size_t i = 1; i < arrayA.size(); ++i) {
        gcdA = getGCD(gcdA, arrayA[i]);
    }

    int gcdB = arrayB[0];
    for (size_t i = 1; i < arrayB.size(); ++i) {
        gcdB = getGCD(gcdB, arrayB[i]);
    }

    int answer = 0;

    // 2. gcdA가 arrayB의 어떤 숫자도 나눌 수 없는지 확인
    if (canDivideNone(gcdA, arrayB)) {
        answer = max(answer, gcdA);
    }

    // 3. gcdB가 arrayA의 어떤 숫자도 나눌 수 없는지 확인
    if (canDivideNone(gcdB, arrayA)) {
        answer = max(answer, gcdB);
    }

    return answer;
}
