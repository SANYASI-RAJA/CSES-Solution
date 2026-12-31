// Problem: Missing Coin Sum Queries
// Link: https://cses.fi/problemset/task/2184
// Topic: Range Queries

#include <bits/stdc++.h>
using namespace std;

static const int MX   = 30;
static const int MAXN = 200000;
static const int LOG  = 18;
static const int INF  = 1000000007;

int n, q;
int arr[MAXN + 1];
int lg2[MAXN + 2];
// sumVal[b][i] = total of coins ∈ bucket b in arr[1…i]
long long sumVal[MX][MAXN + 1];
// stMin[b][k][i] = min coin in bucket b over arr[i…i+2^k−1]
int stMin[MX][LOG][MAXN];

long long get_ans(int l, int r) {
    // l,r are 1-based
    long long reach = 0;
    for (int b = 0; b < MX; b++) {
        long long s = sumVal[b][r] - sumVal[b][l - 1];
        if (s == 0) continue;
        int len = r - l + 1;
        int k   = lg2[len];
        int m1  = stMin[b][k][l - 1];
        int m2  = stMin[b][k][r - (1 << k)];
        int mn  = min(m1, m2);
        if (mn > reach + 1) break;
        reach += s;
    }
    return reach + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> arr[i];

    // build logs
    lg2[1] = 0;
    for (int i = 2; i <= n; i++)
        lg2[i] = lg2[i >> 1] + 1;

    // build prefix sums & base RMQ level
    for (int b = 0; b < MX; b++) {
        sumVal[b][0] = 0;
        for (int i = 1; i <= n; i++) {
            sumVal[b][i] = sumVal[b][i - 1];
            stMin[b][0][i - 1] = INF;
            int x = arr[i];
            if (x > 0) {
                int hb = 31 - __builtin_clz(x);
                if (hb == b) {
                    sumVal[b][i]   += x;
                    stMin[b][0][i - 1] = x;
                }
            }
        }
    }

    // build sparse table
    for (int b = 0; b < MX; b++) {
        for (int k = 1; k < LOG; k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {
                stMin[b][k][i] = min(
                                     stMin[b][k - 1][i],
                                     stMin[b][k - 1][i + (1 << (k - 1))]
                                 );
            }
        }
    }

    while (q--) {
        int L, R;
        cin >> L >> R;
        cout << get_ans(L, R) << "\n";
    }
    return 0;
}
