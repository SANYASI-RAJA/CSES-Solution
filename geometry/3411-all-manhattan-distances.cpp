// Problem: All Manhattan Distances
// Link: https://cses.fi/problemset/task/3411
// Topic: Geometry

#include <bits/stdc++.h>
using namespace std;

typedef __int128 int128;

void print128(int128 x) {
    if (x == 0) {
        cout << "0\n";
        return;
    }
    string s;
    bool neg = false;
    if (x < 0) {
        neg = true;
        x = -x;
    }
    while (x) {
        s += '0' + (x % 10);
        x /= 10;
    }
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    cout << s << '\n';
}

int128 compute_sum(vector<int>& coords) {
    sort(coords.begin(), coords.end());
    int128 total = 0, prefix_sum = 0;
    int n = coords.size();
    for (int i = 0; i < n; ++i) {
        total += int128(coords[i]) * i - prefix_sum;
        prefix_sum += coords[i];
    }
    return total;
}

int main() {
    int n;
    cin >> n;
    vector<int> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
    }

    int128 result = compute_sum(x) + compute_sum(y);
    print128(result);
    return 0;
}
