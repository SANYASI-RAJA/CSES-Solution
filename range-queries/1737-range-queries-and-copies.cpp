// Problem: Range Queries and Copies
// Link: https://cses.fi/problemset/task/1737
// Topic: Range Queries

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
	ll val;
	Node *left, *right;
	Node(ll v = 0, Node* l = nullptr, Node* r = nullptr) : val(v), left(l), right(r) {}
};

Node* build(int l, int r, vector<ll>& a) {
	if (l == r) return new Node(a[l]);
	int m = (l + r) >> 1;
	Node* left = build(l, m, a);
	Node* right = build(m + 1, r, a);
	return new Node(left->val + right->val, left, right);
}

Node* update(Node* node, int l, int r, int pos, ll val) {
	if (l == r) return new Node(val);
	int m = (l + r) >> 1;
	if (pos <= m) {
		Node* left = update(node->left, l, m, pos, val);
		return new Node(left->val + node->right->val, left, node->right);
	} else {
		Node* right = update(node->right, m + 1, r, pos, val);
		return new Node(node->left->val + right->val, node->left, right);
	}
}

ll query(Node* node, int l, int r, int ql, int qr) {
	if (qr < l || r < ql) return 0;
	if (ql <= l && r <= qr) return node->val;
	int m = (l + r) >> 1;
	return query(node->left, l, m, ql, qr) + query(node->right, m + 1, r, ql, qr);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, q;
	cin >> n >> q;
	vector<ll> a(n + 1);
	for (int i = 1; i <= n; i++) cin >> a[i];

	vector<Node*> roots;
	roots.push_back(build(1, n, a));

	while (q--) {
		int t;
		cin >> t;
		if (t == 1) {
			int k, pos;
			ll x;
			cin >> k >> pos >> x;
			roots[k - 1] = update(roots[k - 1], 1, n, pos, x);
		} else if (t == 2) {
			int k, l, r;
			cin >> k >> l >> r;
			cout << query(roots[k - 1], 1, n, l, r) << '\n';
		} else {
			int k;
			cin >> k;
			roots.push_back(roots[k - 1]);
		}
	}
}
