// Problem: Sliding Window Mode
// Link: https://cses.fi/problemset/task/3224
// Topic: Sliding Window Problems

#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k; cin >> n >> k;
    vector<int>a(n);
    for (int i = 0; i < n; i++)cin >> a[i];
    unordered_map<int, int>freq;
    set<pair<int, int>>st;
    auto add = [&](int v) {
        int c = freq[v];
        if (c > 0)st.erase({ -c, v});
        freq[v] = c + 1;
        st.insert({ -(c + 1), v});
    };
    auto remove = [&](int v) {
        int c = freq[v];
        st.erase({ -c, v});
        if (c == 1)freq.erase(v);
        else {freq[v] = c - 1; st.insert({ -(c - 1), v});}
    };
    for (int i = 0; i < k; i++)add(a[i]);
    vector<int>res; res.reserve(n - k + 1);
    res.push_back(st.begin()->second);
    for (int i = k; i < n; i++) {
        remove(a[i - k]);
        add(a[i]);
        res.push_back(st.begin()->second);
    }
    for (int x : res)cout << x << " ";
    cout << endl;
    return 0;
}
