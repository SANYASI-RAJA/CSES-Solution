// Problem: Advertisement
// Link: https://cses.fi/problemset/task/1142
// Topic: Additional Problems I

#include<bits/stdc++.h>
using namespace std;


int main()
{
    int n; cin >> n;
    vector<int>v(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> v[i];
    }
    stack<int>st;
    vector<int>left(n + 2), right(n + 2);
    for (int i = 1; i <= n; ++i)
    {
        while (!st.empty() && v[st.top()] >= v[i])st.pop();
        if (st.empty())left[i] = 1;
        else left[i] = st.top() + 1;
        st.push(i);
    }
    while (!st.empty())st.pop();
    for (int i = n; i >= 1; --i)
    {
        while (!st.empty() && v[st.top()] >= v[i])st.pop();
        if (st.empty())right[i] = n;
        else right[i] = st.top() - 1;
        st.push(i);
    }
    long long res = 0;
    for (int i = 1; i <= n; ++i)
    {
        res = max(res, v[i] * 1ll * (right[i] - left[i] + 1));
    }
    cout << res << endl;
}
