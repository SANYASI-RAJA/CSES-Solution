// Problem: Knight's Tour
// Link: https://cses.fi/problemset/task/1689
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;

int dr[8] = { 2, 1, -1, -2, -2, -1, 1, 2 };
int dc[8] = { 1, 2, 2, 1, -1, -2, -2, -1 };
int board[8][8];

bool inside(int r, int c) { return r >= 0 && r < 8 && c >= 0 && c < 8; }

int degree(int r, int c) {
	int d = 0;
	for (int k = 0; k < 8; ++k) {
		int nr = r + dr[k], nc = c + dc[k];
		if (inside(nr, nc) && !board[nr][nc]) ++d;
	}
	return d;
}

bool dfs(int r, int c, int step) {
	board[r][c] = step;
	if (step == 64) return true;
	array<pair<int, int>, 8> nxt;
	int cnt = 0;
	for (int k = 0; k < 8; ++k) {
		int nr = r + dr[k], nc = c + dc[k];
		if (inside(nr, nc) && !board[nr][nc]) nxt[cnt++] = { degree(nr, nc), k };
	}
	sort(nxt.begin(), nxt.begin() + cnt);
	for (int i = 0; i < cnt; ++i) {
		int k = nxt[i].second;
		int nr = r + dr[k], nc = c + dc[k];
		if (dfs(nr, nc, step + 1)) return true;
	}
	board[r][c] = 0;
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int x, y;
	cin >> x >> y;
	dfs(y - 1, x - 1, 1);
	for (int i = 0; i < 8; ++i) {
		for (int j = 0; j < 8; ++j)
			cout << board[i][j] << (j == 7 ? '\n' : ' ');
	}
}
