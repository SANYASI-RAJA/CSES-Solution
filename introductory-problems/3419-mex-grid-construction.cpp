// Problem: Mex Grid Construction
// Link: https://cses.fi/problemset/task/3419
// Topic: Introductory Problems

#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << (i ^ j) << " ";
        }
        cout << endl;
    }
    return 0;
}
