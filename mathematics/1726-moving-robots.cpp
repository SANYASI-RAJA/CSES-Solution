// Problem: Moving Robots
// Link: https://cses.fi/problemset/task/1726
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

const int N = 8;

int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};

bool inside(int x, int y) {
	return x >= 0 && x < N && y >= 0 && y < N;
}

int main() {
	int k;
	cin >> k;

	vector<vector<double>> prob_empty(N, vector<double>(N, 1.0));

	for (int si = 0; si < N; si++) {
		for (int sj = 0; sj < N; sj++) {

			vector<vector<double>> dp(N, vector<double>(N, 0.0));
			dp[si][sj] = 1.0;

			for (int step = 0; step < k; step++) {
				vector<vector<double>> new_dp(N, vector<double>(N, 0.0));

				for (int i = 0; i < N; i++) {
					for (int j = 0; j < N; j++) {
						if (dp[i][j] == 0) continue;

						int moves = 0;
						for (int d = 0; d < 4; d++) {
							int ni = i + dx[d];
							int nj = j + dy[d];
							if (inside(ni, nj)) moves++;
						}

						for (int d = 0; d < 4; d++) {
							int ni = i + dx[d];
							int nj = j + dy[d];
							if (inside(ni, nj)) {
								new_dp[ni][nj] += dp[i][j] / moves;
							}
						}
					}
				}

				dp = new_dp;
			}

			for (int i = 0; i < N; i++) {
				for (int j = 0; j < N; j++) {
					prob_empty[i][j] *= (1.0 - dp[i][j]);
				}
			}
		}
	}

	double ans = 0.0;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			ans += prob_empty[i][j];
		}
	}

	cout << fixed << setprecision(6) << ans << endl;
}
