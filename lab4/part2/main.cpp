#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;

    int R[1001], Z[1001], S[1001], P[1001];
    long long dp[1001];
    int plan[1001];

    for (int i = 1; i <= N; i++) {
        cin >> R[i];
    }
    for (int i = 1; i <= N; i++) {
        cin >> Z[i];
    }
    for (int i = 1; i <= N; i++) {
        cin >> S[i];
    }
    for (int i = 1; i <= N; i++) {
        cin >> P[i];
    }

    dp[0] = 0;
    for (int i = 1; i <= N; i++) {
        int keep = R[i] - Z[i];
        int change = S[i] - P[i] + R[i] - Z[i];

        if (change > keep) {
            dp[i] = dp[i - 1] + change;
            plan[i] = 1;
        } else {
            dp[i] = dp[i - 1] + keep;
            plan[i] = 0;
        }
    }

    for (int i = 1; i <= N; i++) {
        cout << plan[i];
        if (i < N) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}