// Problem: Substring Order II
// Link: https://cses.fi/problemset/task/2109
// Topic: String Algorithms

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

class SuffixAutomaton {
public:
    struct State {
        int len = 0;
        int link = -1;
        ll cnt = 0;
        ll sum = -1;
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
        st[cur].cnt = 1;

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
                st[cl].cnt = 0;

                while (p != -1 && st[p].to[c] == q) {
                    st[p].to[c] = cl;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = cl;
            }
        }
        last = cur;
    }

    void buildCnt() {
        vector<vector<int>> byLen(sz);
        for (int i = 0; i < sz; i++)
            byLen[st[i].len].push_back(i);

        for (int l = sz - 1; l >= 0; l--)
            for (int u : byLen[l])
                if (st[u].link != -1)
                    st[st[u].link].cnt += st[u].cnt;
    }

    ll buildSum(int u = 0) {
        if (st[u].sum != -1) return st[u].sum;

        ll s = st[u].cnt;
        for (auto& [c, v] : st[u].to)
            s += buildSum(v);

        return st[u].sum = s;
    }

    string findKth(ll k) {
        string res;
        int u = 0;
        while (k >= 0) {
            bool moved = false;
            for (auto& [c, v] : st[u].to) {
                if (st[v].sum <= k) {
                    k -= st[v].sum;
                } else {
                    res.push_back(c);
                    k -= st[v].cnt;
                    u = v;
                    moved = true;
                    break;
                }
            }
            if (!moved) break;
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
    ll k;
    cin >> s >> k;

    SuffixAutomaton sam((int) s.size());
    for (char c : s) sam.extend(c);

    sam.buildCnt();
    sam.buildSum();

    cout << sam.findKth(k - 1) << "\n";
}
