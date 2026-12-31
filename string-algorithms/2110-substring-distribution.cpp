// Problem: Substring Distribution
// Link: https://cses.fi/problemset/task/2110
// Topic: String Algorithms

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

class SuffixAutomaton {
public:
    struct State {
        int len = 0;
        int link = -1;
        map<char, int> to;
    };

    explicit SuffixAutomaton(int maxLen) {
        st.resize(2 * maxLen + 5);
        st[0].len = 0;
        st[0].link = -1;
        sz = 1;
        last = 0;
    }

    void extend(char c) {
        int cur = sz++;
        st[cur].len = st[last].len + 1;

        int p = last;
        while (p != -1 && !st[p].to.count(c)) {
            st[p].to[c] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].to[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int cl = sz++;
                st[cl] = st[q];
                st[cl].len = st[p].len + 1;

                while (p != -1 && st[p].to[c] == q) {
                    st[p].to[c] = cl;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = cl;
            }
        }
        last = cur;
    }

    vector<ll> countByLength(int n) {
        vector<ll> diff(n + 2, 0);
        for (int i = 1; i < sz; i++) {
            int lo = st[st[i].link].len + 1;
            int hi = st[i].len;
            diff[lo] += 1;
            diff[hi + 1] -= 1;
        }

        vector<ll> res(n + 1, 0);
        ll cur = 0;
        for (int len = 1; len <= n; len++) {
            cur += diff[len];
            res[len] = cur;
        }
        return res;
    }

private:
    vector<State> st;
    int sz;
    int last;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int) s.size();

    SuffixAutomaton sam(n);
    for (char c : s) sam.extend(c);

    vector<ll> ans = sam.countByLength(n);

    for (int len = 1; len <= n; len++) {
        cout << ans[len];
        if (len != n) cout << ' ';
    }
    cout << "\n";
}
