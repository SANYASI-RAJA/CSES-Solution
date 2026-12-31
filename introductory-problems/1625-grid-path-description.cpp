// Problem: Grid Path Description
// Link: https://cses.fi/problemset/task/1625
// Topic: Introductory Problems

#include <bits/stdc++.h>
using namespace std;

const int N = 48;
string s;
int p[N];

bool vis[9][9];

int dr[4] = { -1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

int dfs(int i, int r, int c) {
	if (r == 7 && c == 1)
		return i == N;

	if (i == N)
		return 0;

	if ((vis[r][c - 1] && vis[r][c + 1]) && (!vis[r - 1][c] && !vis[r + 1][c])) return 0;
	if ((vis[r - 1][c] && vis[r + 1][c]) && (!vis[r][c - 1] && !vis[r][c + 1])) return 0;

	vis[r][c] = true;

	int ans = 0;

	if (p[i] < 4) {
		int nr = r + dr[p[i]];
		int nc = c + dc[p[i]];
		if (!vis[nr][nc])
			ans += dfs(i + 1, nr, nc);
	} else {
		for (int d = 0; d < 4; d++) {
			int nr = r + dr[d];
			int nc = c + dc[d];
			if (!vis[nr][nc])
				ans += dfs(i + 1, nr, nc);
		}
	}

	vis[r][c] = false;
	return ans;
}

int main() {
	cin >> s;

	for (int i = 0; i < N; i++) {
		if (s[i] == 'U') p[i] = 0;
		else if (s[i] == 'R') p[i] = 1;
		else if (s[i] == 'D') p[i] = 2;
		else if (s[i] == 'L') p[i] = 3;
		else p[i] = 4;
	}

	for (int i = 0; i < 9; i++) {
		vis[0][i] = vis[8][i] = true;
		vis[i][0] = vis[i][8] = true;
	}

	cout << dfs(0, 1, 1);
}
