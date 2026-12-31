// Problem: Distinct Values Subarrays
// Link: https://cses.fi/problemset/task/3420
// Topic: Sorting and Searching

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    unordered_set<int> seen;
    long long ans = 0;
    int left = 0;

    for (int right = 0; right < n; ++right) {
        while (seen.count(a[right])) {
            seen.erase(a[left++]);
        }
        seen.insert(a[right]);
        ans += right - left + 1;
    }

    cout << ans << "\n";
    return 0;
}
