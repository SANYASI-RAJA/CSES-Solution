// Problem: Maximum Xor Subarray
// Link: https://cses.fi/problemset/task/1655
// Topic: Bitwise Operations

#include<bits/stdc++.h>
using namespace std;
const int N = 200005;
int T[N * 30][2];
int cnt = 0;
void update(int x) {
    for (int i = 29, v = 0; i >= 0; i--) {
        bool a = (x >> i) & 1;
        if (!T[v][a])T[v][a] = ++cnt;
        v = T[v][a];
    }
}

int get(int x) {
    int res = 0;
    for (int i = 29, v = 0; i >= 0; i--) {
        bool a = (x >> i) & 1;
        if (T[v][a ^ 1]) {
            res |= (1 << i);
            v = T[v][a ^ 1];
        }
        else v = T[v][a];
    }
    return res;
}

int main()
{
    int n; cin >> n;
    int xr = 0, res = 0;
    update(0);
    for (int i = 0; i < n; ++i)
    {
        int a; cin >> a;
        xr ^= a;
        res = max(res, get(xr));
        update(xr);
    }
    cout << res << endl;
}
