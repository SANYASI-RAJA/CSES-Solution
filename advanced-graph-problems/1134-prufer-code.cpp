// Problem: Prüfer Code
// Link: https://cses.fi/problemset/task/1134
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;


int main()
{
    int n; cin >> n;
    vector<int>v(n - 2), cnt(n + 1);
    for (int i = 0; i < n - 2; ++i)
    {
        cin >> v[i];
        cnt[v[i]]++;
    }
    set<int>st;
    for (int i = 1; i <= n ; ++i)
    {
        if (cnt[i] == 0) {
            st.insert(i);
        }
    }
    for (auto itt : v) {
        auto it = *st.begin();
        cout << it << " " << itt << endl;
        st.erase(it);
        if (--cnt[itt] == 0)st.insert(itt);

    }
    cout << *st.begin() << " " << *st.rbegin() << endl;

}
