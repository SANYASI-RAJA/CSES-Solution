// Problem: K Subset Xors
// Link: https://cses.fi/problemset/task/3192
// Topic: Bitwise Operations

#include<bits/stdc++.h>
using namespace std;

const int d = 31;
int basis[d];
int sz = 0;

void insertVector(int mask) {
    for (int i = d - 1; i >= 0; i--) {
        if (!(mask & (1 << i))) continue;

        if (!basis[i]) {
            basis[i] = mask;
            sz++;
            return;
        }
        mask ^= basis[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        insertVector(x);
    }

    for (int i = d - 1; i >= 0; i--) {
        if (!basis[i]) continue;
        for (int j = i - 1; j >= 0; j--) {
            if (basis[j] && (basis[i] & (1 << j))) {
                basis[i] ^= basis[j];
            }
        }
    }

    vector<int> b;
    for (int i = 0; i < d; i++) {
        if (basis[i]) b.push_back(basis[i]);
    }

    int free = n - sz;
    long long repeat = (free >= 60 ? k : (1LL << free));

    vector<int> ans;
    long long total = 1LL << sz;

    for (long long mask = 0; mask < total && (long long)ans.size() < k; mask++) {
        int xr = 0;
        for (int i = 0; i < sz; i++) {
            if (mask & (1LL << i))
                xr ^= b[i];
        }
        for (long long r = 0; r < repeat && (long long)ans.size() < k; r++) {
            ans.push_back(xr);
        }
    }

    sort(ans.begin(), ans.end());

    for (int i = 0; i < k; i++) {
        cout << ans[i] << " ";
    }
    cout << "\n";

    return 0;
}
