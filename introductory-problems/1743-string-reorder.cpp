// Problem: String Reorder
// Link: https://cses.fi/problemset/task/1743
// Topic: Introductory Problems

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;
    int n = s.size();
    vector<int> cnt(26, 0);
    for (char c : s) cnt[c - 'A']++;
    int mx = *max_element(cnt.begin(), cnt.end());
    if (mx > (n + 1) / 2) {
        cout << "-1\n";
        return 0;
    }
    string res;
    res.reserve(n);
    int prev = -1;
    for (int i = 0; i < n; i++) {
        int rem = n - i - 1;
        for (int c = 0; c < 26; c++) {
            if (cnt[c] == 0 || c == prev) continue;
            cnt[c]--;
            int M = 0;
            for (int k = 0; k < 26; k++) {
                M = max(M, cnt[k]);
            }
            if (M <= (rem + 1) / 2) {
                res.push_back(char('A' + c));
                prev = c;
                break;
            }
            cnt[c]++;
        }
    }
    cout << res << "\n";
    return 0;
}
