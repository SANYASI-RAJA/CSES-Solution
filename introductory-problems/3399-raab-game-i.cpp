// Problem: Raab Game I
// Link: https://cses.fi/problemset/task/3399
// Topic: Introductory Problems

#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, a, b;
        cin >> n >> a >> b;
        if (a + b > n || ((a == 0) ^ (b == 0))) {
            cout << "NO\n";
            continue;
        }
        cout << "YES\n";
        vector<int> P(n), Q(n);
        for (int i = 0; i < n; i++) P[i] = i + 1;
        if (a == 0 && b == 0) {
            Q = P;
        } else {
            int d = n - (a + b);
            for (int i = 0; i < d; i++) {
                Q[i] = P[i];
            }
            int m = a + b;
            for (int j = 0; j < m; j++) {
                int src = (j - b % m + m) % m;
                Q[d + j] = P[d + src];
            }
        }
        for (int i = 0; i < n; i++) {
            cout << P[i] << (i + 1 < n ? ' ' : '\n');
        }
        for (int i = 0; i < n; i++) {
            cout << Q[i] << (i + 1 < n ? ' ' : '\n');
        }
    }
    return 0;
}
