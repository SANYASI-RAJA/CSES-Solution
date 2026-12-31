// Problem: Concert Tickets
// Link: https://cses.fi/problemset/task/1091
// Topic: Sorting and Searching

#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define endl "\n"
#define pb push_back
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define sz size()
#define ifyn  if(temp==0) cout<<"NO"<<endl;else cout<<"YES"<<endl;
const int M=1e9+7;
int main()
{   ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,m;cin>>n>>m;
    std::vector<int> v(n);
    std::vector<int> w(m);
    set<pair<int,int>> a;
    for (int i = 0; i < n; ++i)
    {
        cin>>v[i];
        a.insert({v[i],i});
    }
    for (int i = 0; i < m; ++i)
    {
        cin>>w[i];
    }
    for (int i = 0; i < m; ++i)
    {
        auto match=a.lower_bound({w[i]+1,0});
        if(match==a.begin())
            cout<<"-1"<<endl;
        else
        {
            match--;
            cout<<(*match).first<<endl;
            a.erase(match);
        }
    }




}
