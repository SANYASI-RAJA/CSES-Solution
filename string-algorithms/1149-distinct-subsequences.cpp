// Problem: Distinct Subsequences
// Link: https://cses.fi/problemset/task/1149
// Topic: String Algorithms

#include <bits/stdc++.h>
using namespace std;

const int M = 1e9 + 7;

int main() {
	string s; cin >> s;
	s = '#' + s;
	int n = s.size();
	vector<long long>dp(n + 2, 0);
	map<int, int>mp;
	dp[0] = 1;
	for (int i = 1; i < n; ++i)
	{
		int last = mp[s[i] - 'a'];
		dp[i] = dp[i - 1];
		dp[i] += (dp[i - 1] - (last ? dp[last - 1] : 0));
		dp[i] += M;
		dp[i] %= M;
		mp[s[i] - 'a'] = i;
	}

	cout << (dp[n - 1] - 1 + M) % M << endl;

}
