// Problem: Apartments
// Link: https://cses.fi/problemset/task/1084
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
    int a,b,n;cin>>a>>b>>n;
    std::vector<int> v(a);
    std::vector<int> w(b);
    for (int i = 0; i < a; ++i)
    cin>>v[i];
for (int i = 0; i < a; ++i)
    cin>>w[i];
    sort(v.begin(), v.end());
    sort(w.begin(), w.end());
    int count=0;
    int i=0,j=0;
    
    while(i<a)
    {
        while(j<b&&w[j]<v[i]-n)
            j++;
        if(abs(v[i]-w[j])<=n)
        {
           count++;
           j++;
           i++;
        }
        
        else
            i++;
        
    }
    cout<<count<<endl;
}
