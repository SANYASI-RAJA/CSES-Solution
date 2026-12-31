// Problem: Sliding Window Sum
// Link: https://cses.fi/problemset/task/3220
// Topic: Sliding Window Problems

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, k, x, a, b, c;
    cin >> n >> k >> x >> a >> b >> c;

    vector<long long> window(k);
    window[0] = x;
    for (int i = 1; i < k; ++i) {
        window[i] = (a * window[i - 1] + b) % c;
    }

    long long sum = 0, res = 0;
    for (int i = 0; i < k; ++i) sum += window[i];
    res ^= sum;

    long long prev = window[k - 1];
    for (int i = k; i < n; ++i) {
        long long curr = (a * prev + b) % c;
        sum += curr - window[i % k];
        res ^= sum;
        window[i % k] = curr;
        prev = curr;
    }

    cout << res << '\n';
    return 0;
}
