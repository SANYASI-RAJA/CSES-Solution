// Problem: Maximum Manhattan Distances
// Link: https://cses.fi/problemset/task/3410
// Topic: Geometry

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;

    long long minA = 1e18, maxA = -1e18;
    long long minB = 1e18, maxB = -1e18;

    for (int i = 0; i < n; ++i) {
        long long x, y;
        cin >> x >> y;
        long long a = x + y;
        long long b = x - y;

        minA = min(minA, a);
        maxA = max(maxA, a);
        minB = min(minB, b);
        maxB = max(maxB, b);

        long long maxDist = max(maxA - minA, maxB - minB);
        cout << maxDist << "\n";
    }

    return 0;
}
