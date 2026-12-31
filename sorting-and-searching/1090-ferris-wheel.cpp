// Problem: Ferris Wheel
// Link: https://cses.fi/problemset/task/1090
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
    int n,b;cin>>n>>b;
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i)
    {
        cin>>v[i];
    }
    sort(v.begin(), v.end());
    int count=0;
    int i = 0,j=n-1;
    for (; i<=j; )
    {
        
        if(i==j)
        {
            count++;
            break;
        }
        if(v[i]+v[j]<=b)
        {
            count++;
            i++;
            j--;
        }
        else 
        {
            count++;
            j--;
        }


    }
cout<<count;

}
