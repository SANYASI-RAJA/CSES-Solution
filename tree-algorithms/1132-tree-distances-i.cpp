// Problem: Tree Distances I
// Link: https://cses.fi/problemset/task/1132
// Topic: Tree Algorithms

#include<bits/stdc++.h>
using namespace std;

int dp[200005];
int ht[200005];

void dfs1(int u, int par, vector<int>adj[])
{
    for (auto it : adj[u])
    {
        if (it != par)
        {
            dfs1(it, u, adj);
            ht[u] = max(ht[it] + 1, ht[u]);
        }
    }
}

void dfs2(int u, int par, int par_val, vector<int>adj[])
{
    int mx1 = -1, mx2 = -1;
    for (auto it : adj[u]) {
        if (it != par) {
            if (ht[it] >= mx1) {
                mx2 = mx1;
                mx1 = ht[it];

            }
            else if (ht[it] > mx2) {
                mx2 = ht[it];
            }
        }
    }


    for (auto it : adj[u]) {
        if (it != par) {
            int new_par_val = par_val;
            if (ht[it] == mx1) {
                new_par_val = max(new_par_val, mx2);
            }
            else
                new_par_val = max(new_par_val, mx1);
            dfs2(it, u, new_par_val + 1, adj);
            dp[u] = max(dp[u], ht[it] + 1);

        }
    }
    dp[u] = max(dp[u], par_val + 1);

}


int main()
{
    int n; cin >> n;
    std::vector<int>adj[n + 1];

    for (int i = 0; i < n - 1; ++i)
    {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs1(1, -1, adj);
    // for (int i = 1; i <= n; i++)
    // {
    //     cout << ht[i] << " ";
    // }
    dfs2(1, -1, -1, adj);
    for (int i = 1; i <= n; i++)
    {
        cout << dp[i] << " ";
    }


}
