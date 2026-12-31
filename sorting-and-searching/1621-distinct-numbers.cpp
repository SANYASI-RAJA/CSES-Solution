// Problem: Distinct Numbers
// Link: https://cses.fi/problemset/task/1621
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
     
        int n; cin>>n;
        std::vector<ll> v(n);
       
        for(int i=0;i<n;i++)
            cin>>v[i];
        sort(v.begin(), v.end());
        int count=0;
    for (int i = 0; i < n; ++i)
    {
        if(v[i]!=v[i+1])
            count++;
    }
    cout<<count;
}
