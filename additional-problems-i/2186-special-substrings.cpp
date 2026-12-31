// Problem: Special Substrings
// Link: https://cses.fi/problemset/task/2186
// Topic: Additional Problems I

#include<bits/stdc++.h>
using namespace std;


int main()
{
    string s; cin >> s;
    map<char, int>hash;
    int k = 0;
    for (auto it : s) {
        if (!hash.count(it)) {
            hash[it] = k++;
        }
    }
    map<vector<int>, int>cnt;
    vector<int>freq(k);
    cnt[freq] = 1;
    long long res = 0;
    for (auto it : s) {
        freq[hash[it]]++;
        int mx = *max_element(freq.begin(), freq.end());
        for (auto& itt : freq)itt -= mx;
        res += cnt[freq];
        cnt[freq]++;
    }
    cout << res << endl;
}
