// Problem: Sliding Window Cost
// Link: https://cses.fi/problemset/task/1077
// Topic: Sliding Window Problems

#include<bits/stdc++.h>
using namespace std;
#define int long long


signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k; cin >> n >> k;
    vector<int>v(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> v[i];
    }
    multiset<int>low, high;
    int sm1 = 0, sm2 = 0;
    for (int i = 0; i < n; ++i)
    {
        if (i >= k) {
            if (low.find(v[i - k]) != low.end()) {
                sm1 -= v[i - k];
                low.erase(low.find(v[i - k]));
            }
            else {
                sm2 -= v[i - k];
                high.erase(high.find(v[i - k]));
            }
        }

        int len1 = low.size(), len2 = high.size();
        if (len1 <= len2) {
            low.insert(v[i]);
            sm1 += v[i];
        }
        else {
            high.insert(v[i]);
            sm2 += v[i];
        }
        len1 = low.size(), len2 = high.size();
        if (len1 != 0 && len2 != 0) {
            int first = *(low.rbegin());
            int second = *(high.begin());
            if (first > second) {
                sm1 += (second - first);
                sm2 += (first - second);
                low.erase(low.find(first));
                high.erase(high.find(second));
                low.insert(second);
                high.insert(first);
            }
        }
        if (i >= (k - 1)) {
            int median = *low.rbegin();
            int len1 = low.size(), len2 = high.size();
            int res = (len1 * median) - sm1 + (sm2 - (len2 * median));
            cout << res << " " ;
        }
    }
}
