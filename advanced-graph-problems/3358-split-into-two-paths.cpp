// Problem: Split into Two Paths
// Link: https://cses.fi/problemset/task/3358
// Topic: Advanced Graph Problems

#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;

// ---------- fast input ----------
static inline int readInt() {
    static char buf[1 << 20];
    static int len = 0, pos = 0;
    auto gc = [&]() -> int {
        if (pos == len) {
            len = (int)fread(buf, 1, sizeof(buf), stdin);
            pos = 0;
            if (len == 0) return -1;
        }
        return buf[pos++];
    };
    int c = gc();
    while (c == ' ' || c == '\n' || c == '\r') c = gc();
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

// ---------- fast output ----------
static char outBuf[1 << 24];
static int outPos = 0;
static inline void writeInt(int x) {
    if (x == 0) { outBuf[outPos++] = '0'; return; }
    if (x < 0) { outBuf[outPos++] = '-'; x = -x; }
    char tmp[12];
    int t = 0;
    while (x > 0) { tmp[t++] = char('0' + x % 10); x /= 10; }
    while (t > 0) outBuf[outPos++] = tmp[--t];
}
static inline void writeChar(char c) { outBuf[outPos++] = c; }
static inline void flushOut() { fwrite(outBuf, 1, outPos, stdout); }

int n, m;
vector<int> head_, adjTo;
vector<int> matchL, matchR, dist_;
const int INF = INT_MAX;

vector<int> bfsQ;

bool bfs() {
    int qh = 0, qt = 0;
    for (int u = 0; u < n; u++) {
        if (matchL[u] == -1) { dist_[u] = 0; bfsQ[qt++] = u; }
        else dist_[u] = INF;
    }
    bool found = false;
    while (qh < qt) {
        int u = bfsQ[qh++];
        int e = head_[u], eEnd = head_[u + 1];
        for (; e < eEnd; e++) {
            int v = adjTo[e];
            int w = matchR[v];
            if (w == -1) found = true;
            else if (dist_[w] == INF) { dist_[w] = dist_[u] + 1; bfsQ[qt++] = w; }
        }
    }
    return found;
}

vector<int> stU, stV, stP;

bool dfsIter(int s) {
    int top = 0;
    stU[0] = s;
    stP[0] = head_[s];

    while (top >= 0) {
        int u = stU[top];
        int uEnd = head_[u + 1];
        bool moved = false;

        while (stP[top] < uEnd) {
            int v = adjTo[stP[top]++];
            int w = matchR[v];
            if (w == -1) {
                matchL[u] = v; matchR[v] = u;
                top--;
                while (top >= 0) {
                    int uu = stU[top];
                    int vv = stV[top];
                    matchL[uu] = vv; matchR[vv] = uu;
                    top--;
                }
                return true;
            }
            if (dist_[w] == dist_[u] + 1) {
                stV[top] = v;
                top++;
                stU[top] = w;
                stP[top] = head_[w];
                moved = true;
                break;
            }
        }
        if (!moved) {
            dist_[u] = INF;
            top--;
        }
    }
    return false;
}

int main() {
    n = readInt();
    m = readInt();

    vector<int> a(m), b(m), deg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        a[i] = readInt() - 1;
        b[i] = readInt() - 1;
        deg[a[i]]++;
    }
    head_.assign(n + 1, 0);
    for (int i = 0; i < n; i++) head_[i + 1] = head_[i] + deg[i];
    adjTo.assign(m, 0);
    {
        vector<int> ptr(head_.begin(), head_.end());
        for (int i = 0; i < m; i++) adjTo[ptr[a[i]]++] = b[i];
    }

    matchL.assign(n, -1);
    matchR.assign(n, -1);
    dist_.assign(n, 0);
    bfsQ.assign(n, 0);

    stU.assign(n + 1, 0);
    stV.assign(n + 1, 0);
    stP.assign(n + 1, 0);

    int matching = 0;
    while (bfs()) {
        for (int u = 0; u < n; u++)
            if (matchL[u] == -1 && dfsIter(u)) matching++;
    }

    int pathCover = n - matching;
    if (pathCover > 2) {
        writeChar('N'); writeChar('O'); writeChar('\n');
        flushOut();
        return 0;
    }
    writeChar('Y'); writeChar('E'); writeChar('S'); writeChar('\n');

    vector<int> nxt(n, -1);
    for (int u = 0; u < n; u++) if (matchL[u] != -1) nxt[u] = matchL[u];
    vector<char> hasPred(n, 0);
    for (int u = 0; u < n; u++) if (nxt[u] != -1) hasPred[nxt[u]] = 1;

    vector<int> starts;
    for (int u = 0; u < n; u++) if (!hasPred[u]) starts.push_back(u);

    auto buildPath = [&](int s) {
        vector<int> path;
        for (int cur = s; cur != -1; cur = nxt[cur]) path.push_back(cur + 1);
        return path;
    };

    vector<int> p1 = buildPath(starts[0]);
    vector<int> p2 = (pathCover == 2) ? buildPath(starts[1]) : vector<int> {};

    writeInt((int)p1.size());
    for (int x : p1) { writeChar(' '); writeInt(x); }
    writeChar('\n');

    writeInt((int)p2.size());
    for (int x : p2) { writeChar(' '); writeInt(x); }
    writeChar('\n');

    flushOut();
    return 0;
}
