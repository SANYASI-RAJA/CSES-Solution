// Problem: Permutation Order
// Link: https://cses.fi/problemset/task/3397
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	vector<ll> fact(21, 1);
	for (int i = 1; i <= 20; i++) fact[i] = fact[i - 1] * i;

	int t;
	cin >> t;

	while (t--) {
		int type;
		cin >> type;

		if (type == 1) {
			int n;
			ll k;
			cin >> n >> k;
			k--;

			vector<int> nums;
			for (int i = 1; i <= n; i++) nums.push_back(i);

			vector<int> ans;

			for (int i = n; i >= 1; i--) {
				ll f = fact[i - 1];
				int idx = k / f;
				k %= f;

				ans.push_back(nums[idx]);
				nums.erase(nums.begin() + idx);
			}

			for (int x : ans) cout << x << " ";
			cout << '\n';
		}
		else {
			int n;
			cin >> n;

			vector<int> p(n);
			for (int i = 0; i < n; i++) cin >> p[i];

			vector<int> nums;
			for (int i = 1; i <= n; i++) nums.push_back(i);

			ll k = 0;

			for (int i = 0; i < n; i++) {
				int idx = find(nums.begin(), nums.end(), p[i]) - nums.begin();
				k += idx * fact[n - i - 1];
				nums.erase(nums.begin() + idx);
			}

			cout << k + 1 << '\n';
		}
	}
}
