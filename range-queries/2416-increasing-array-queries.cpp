// Problem: Increasing Array Queries
// Link: https://cses.fi/problemset/task/2416
// Topic: Range Queries

#include<bits/stdc++.h>
using namespace std;

#define int long long


signed main() {
    int n, q; cin >> n >> q;
    vector<int>v(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> v[i];
    }
    v.push_back(INT_MAX);
    vector<vector<int>>query(q, vector<int>(3));
    for (int i = 0; i < q; ++i)
    {
        cin >> query[i][0] >> query[i][1];
        query[i][0]--;
        query[i][1]--;
        query[i][2] = i;
    }
    sort(query.begin(), query.end());

    vector<int>res(q);
    vector<int>suf(n + 2), sm(n + 5);
    vector<int>st{n};
    int i = n - 1, j = q - 1;
    for (; i >= 0 && j >= 0 ; --i)
    {
        suf[i] = suf[i + 1] + v[i];
        while (st.size() && v[st.back()] <= v[i])st.pop_back();
        int ind = st.size() ? st.back() : n;
        sm[i] = sm[ind] + v[i] * (ind - i);
        st.push_back(i);

        while (j >= 0 && query[j][0] == i) {
            int l = query[j][0];
            int r = query[j][1];
            int k = query[j][2];
            j--;
            int ind1 = *--upper_bound(st.rbegin(), st.rend(), r);

            res[k] = sm[l] - sm[ind1] + (ind1 < n ? v[ind1] : 0) * (r - ind1 + 1);
            res[k] -= (suf[l] - suf[r + 1]);
        }
    }
    for (auto it : res) {
        cout << it << " ";
    }


}
