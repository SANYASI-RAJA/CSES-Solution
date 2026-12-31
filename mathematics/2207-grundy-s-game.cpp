// Problem: Grundy's Game
// Link: https://cses.fi/problemset/task/2207
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

int mxn = 2002;
vector<int>mex(mxn);

int findmex(int n) {
	vector<int>v;
	for (int i = 1; i < n; ++i)
	{
		if (i != n - i) {
			v.push_back(mex[i]^mex[n - i]);
		}
	}
	set<int>st;
	for (auto it : v)st.insert(it);
	for (int i = 0; i <= n; ++i)
	{
		if (st.find(i) == st.end())return i;
	}
	return 0;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	for (int i = 3; i < mxn; ++i)
	{
		mex[i] = findmex(i);
	}
	int t; cin >> t;
	while (t--) {
		int n; cin >> n;
		if (n > mxn || mex[n])cout << "first" << endl;
		else {
			cout << "second" << endl;
		}
	}

}
