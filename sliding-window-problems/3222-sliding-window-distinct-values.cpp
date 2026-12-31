// Problem: Sliding Window Distinct Values
// Link: https://cses.fi/problemset/task/3222
// Topic: Sliding Window Problems

#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int ll
#define endl "\n"
#define sp " "
#define pb push_back

const int MOD = 1e9 + 7;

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
    map<int, int>mp;
    set<int>st;
    int res = 0;
    for (int i = 0; i < n; ++i)
    {
        st.insert(v[i]);
        mp[v[i]]++;
        if (i >= k) {
            if (--mp[v[i - k]] == 0)st.erase(v[i - k]);
        }
        if (i >= k - 1) {
            cout << st.size() << " ";
        }


    }

}
