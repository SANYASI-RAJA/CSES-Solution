// Problem: Number of Subset Xors
// Link: https://cses.fi/problemset/task/3211
// Topic: Bitwise Operations

#include<bits/stdc++.h>
using namespace std;
const int d = 31;
int basis[d];

int sz;

void insertVector(int mask) {
    for (int i = d - 1; i >= 0; i--) {
        if ((mask & 1 << i) == 0) continue;

        if (!basis[i]) {
            basis[i] = mask;
            ++sz;

            return;
        }

        mask ^= basis[i];
    }
}

int main() {
    int n; cin >> n;
    for (int i = 0; i < n; ++i)
    {
        int a; cin >> a;
        insertVector(a);
    }
    int distinct_xor = (1 << sz);
    int max_xor = 0;
    for (int i = d - 1; i >= 0; i--) {
        if (!basis[i]) continue;

        if (max_xor & 1 << i) continue;

        max_xor ^= basis[i];
    }
    cout << distinct_xor << endl;
}
