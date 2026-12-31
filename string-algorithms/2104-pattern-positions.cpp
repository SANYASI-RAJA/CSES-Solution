// Problem: Pattern Positions
// Link: https://cses.fi/problemset/task/2104
// Topic: String Algorithms

#include<bits/stdc++.h>
using namespace std;

const int N = 500010;
int RA[N], tempRA[N];
int SA[N], tempSA[N];
int c[N];

void countingSort(int k, int n) {
    // up to 255 ASCII chars or length of n
    int i, sum, maxi = max(300, n);
    memset(c, 0, sizeof c);
    // count the frequency of each integer rank
    for (i = 0; i < n; i++)
        c[i + k < n ? RA[i + k] : 0]++;

    for (i = sum = 0; i < maxi; i++) {
        int t = c[i]; c[i] = sum; sum += t;
    }
    // shuffle the suffix array if necessary
    for (i = 0; i < n; i++)
        tempSA[c[SA[i] + k < n ? RA[SA[i] + k] : 0]++] = SA[i];

    for (i = 0; i < n; i++)
        SA[i] = tempSA[i];
}

void constructSA(string &s ) {
    int i, k, r;
    int n = s.size();
    // initial rankings
    for (i = 0; i < n; i++) RA[i] = s[i];
    // initial SA: {0, 1, 2, ..., n-1}
    for (i = 0; i < n; i++) SA[i] = i;
    // repeat sorting process log n times
    for (k = 1; k < n; k <<= 1) {
        // actually radix sort: sort based on the second item
        countingSort(k, n);
        // then (stable) sort based on the first item
        countingSort(0, n);
        // re-ranking; start from rank r = 0
        tempRA[SA[0]] = r = 0;
        // compare adjacent suffixes
        for (i = 1; i < n; i++)
            // if same pair => same rank r; otherwise, increase r
            tempRA[SA[i]] = (RA[SA[i]] == RA[SA[i - 1]] && RA[SA[i] + k] == RA[SA[i - 1] + k]) ? r : ++r;
        for (i = 0; i < n; i++)
            RA[i] = tempRA[i];
        // nice optimization trick
        if (RA[SA[n - 1]] == n - 1) break;
    }
}

int check(int mid, int n, string &s, string &s1) {
    int flag = -1;
    int size = s1.size();
    int st = SA[mid];
    if (n - st >= size) {
        flag = 0;
    }
    for (int i = 0; i < min(n - st, size); ++i)
    {
        if (s[st + i] > s1[i]) {
            return 1;
        }
        if (s[st + i] < s1[i]) {
            return -1;
        }

    }
    return flag;
}

class SGTree {
    vector<int>seg;
public:
    SGTree(int n)
    {
        seg.resize(4 * n);
    }

    void build (int ind, int low, int high, vector<int>&arr)
    {
        if (low == high)
        {
            seg[ind] = arr[low];
            return;
        }

        int mid = (low + high) >> 1;
        build(2 * ind + 1, low, mid, arr);
        build(2 * ind + 2, mid + 1, high, arr);
        seg[ind] = min(seg[2 * ind + 1] , seg[2 * ind + 2]);
    }

    int query(int ind, int low, int high, int l, int r)
    {
        if (r < low || high < l)return INT_MAX;

        if (l <= low && high <= r)return seg[ind];

        int mid = (low + high) >> 1;
        int left = query(2 * ind + 1, low, mid, l, r);
        int right = query(2 * ind + 2, mid + 1, high, l, r);
        return min(left , right);
    }

    void update(int ind, int low, int high, int i, int val)
    {
        if (low == high)
        {
            seg[ind] = val;
            return;
        }

        int mid = (low + high) >> 1;
        if (i <= mid)update(2 * ind + 1, low, mid, i, val);
        else update(2 * ind + 2, mid + 1, high, i, val);
        seg[ind] = min(seg[2 * ind + 1] , seg[2 * ind + 2]);
    }

};

int solve(string &s, string &s1, int n, SGTree &sgt) {
    int left = 0, right = n - 1;
    int res = -1, l = 0, r = n - 1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        int val = check(mid, n, s, s1);
        if (val == 0) {
            res = mid;
            r = mid - 1;
        }
        else if (val == -1) {
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }
    if (res == -1) {
        return -2;
    }
    left = res;
    l = left, r = right;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        int val = check(mid, n, s, s1);
        if (val == 0) {
            res = mid;
            l = mid + 1;
        }
        else if (val == -1) {
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }
    right = res;
    int fres = sgt.query(0, 0, n - 1, left, right);
    return fres;
}

signed main() {
    string s; cin >> s;
    int n = s.size() + 1 ;
    s += '$'; // add terminating character
    vector<int>suffix_array(n);

    constructSA(s);
    for (int i = 0; i < n; ++i)
    {
        suffix_array[i] = SA[i];
    }
    SGTree sgt(n);
    sgt.build(0, 0, n - 1, suffix_array);
    int m; cin >> m;
    vector<int>res(m);
    for (int i = 0; i < m; ++i)
    {
        string s1; cin >> s1;
        res[i] = solve(s, s1, n, sgt);
    }
    for (int i = 0; i < m; ++i)
    {
        cout << res[i] + 1 << endl;
    }

}
