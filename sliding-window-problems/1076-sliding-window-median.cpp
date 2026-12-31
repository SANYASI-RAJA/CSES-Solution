// Problem: Sliding Window Median
// Link: https://cses.fi/problemset/task/1076
// Topic: Sliding Window Problems

#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
#define indexed_multiset tree<int,null_type,less_equal<int>,rb_tree_tag,tree_order_statistics_node_update>

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k; cin >> n >> k;
    vector<int>v(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> v[i];
    }
    vector<int>res;
    indexed_multiset st;
    int ind = (k - 1) / 2;

    for (int i = 0; i < k; ++i)
    {
        st.insert(v[i]);
    }

    int val = *(st.find_by_order(ind));
    res.push_back(val);
    for (int i = k; i < n; ++i)
    {
        auto curr = st.find_by_order(st.order_of_key(v[i - k]));
        if (curr != st.end()) {
            st.erase(curr);
        }
        st.insert(v[i]);
        val = *(st.find_by_order(ind));
        res.push_back(val);
    }
    for (int i = 0; i < res.size(); ++i)
    {
        cout << res[i] << " ";
    }

}
