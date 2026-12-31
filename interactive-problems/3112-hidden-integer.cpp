// Problem: Hidden Integer
// Link: https://cses.fi/problemset/task/3112
// Topic: Interactive Problems

#include<bits/stdc++.h>
using namespace std;


signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int res = 1e9;
    int l = 1, r = 1e9;
    while (l < r) {
        int mid = l + (r - l) / 2;
        cout << "? " << mid << endl;
        string s; cin >> s;
        if (s == "NO") {
            res = mid;
            r = mid;
        }
        else {
            l = mid + 1;
        }
    }
    cout << "! " << res << endl;

}
