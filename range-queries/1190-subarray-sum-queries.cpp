// Problem: Subarray Sum Queries
// Link: https://cses.fi/problemset/task/1190
// Topic: Range Queries

 //                                               ॐ भूर्भुव: स्व: तत्सवितुर्वरेण्यं भर्गो देवस्य धीमहि धियो यो न: प्रचोदयात्।



 //                                                                                                  san
 //                                                                                                sanyasi
 //                                                                                              sanyasiraja    
 //                                                                                                sanyasi                                                        
 //                                                            sanyasisanyasi                        san                      sanyasisanyasisan
 //                                                                sanyasisanyasis                                      sanyasisanyasisan
 //                                                                     sanyasisanyasisanyas                      sanyasisanyasisanyas
 //                                                                          sanyasisanyasisanyas            sanyasisanyasisanyas
 //                                                                                 sanyasisanyasisanyasisanyasisanyasisanya
 //                                                                                         sanyasisanyasisanyasisany
 //                                                    sanyasisanyasisan                     
 //                                                sanyasisanyasisanyasisany         
 //                                            sanyasisanyasisanyas    sanyasi
 //                                        sanyasisanyasisanyas         sanyasi
 //                                    sanyasisanyasisanyas               sanyasi
 //                                 sanyasisanyasisan                    sanyasi
 //                                                                       sanyasi
 //                                                                       sanyasi
 //                                                                      sanyasi                            sanyasisanyasisan
 //                                                                     sanyasi                        sanyasisanyasisanyasisanyas
 //                                                                    sanyasi                     sanyasisanyasisanyasisanyasisanyansi
 //                                                                   sanyasi                  sanyasisanyasissanyasisanyasisanyasisanyasisan
 //                                                                  sanyasi                 sanyasisanyasis                  sanyasisanyasisan
 //                                                                sanyasi                 sanyasisanyasis                         sanyasisanyasis              
 //                                                              sanyasi                sanyasisanyasis                                sanyasisanyas           
 //                                                           sanyasisan              sanyasisanyasis                                    sanyasisanyas        
 //                                                        sanyasisany              sanyasisanyasis                                        sanyasisanyas
 //                                                     sanyasisanya              sanyasisanyasis                                            sanyasisanyas
 //                                                  sanyasisanyasi              sanyasisanyasis                                               sanyasisanya
 //                                                  sanyasisanyasi             sanyasisanyasis                                                  sanyasisany
 //                                                     sanyasisanya           sanyasisanyasis                                                    sanyasisany
 //                                                       sanyasisany         sanyasisanyasis                                                      sanyasisany
 //                                                          sanyasisa       sanyasisanyasisa                                                      sanyasisany
 //                                                             sanyasi                                                                            sanyasisany
 //                                                               sanyasi                     sany                                                 sanyasisany
 //                                                                 sanyasi                   sany                                                sanyasisany
 //                                                                   sanyasi                 sany                                               sanyasisanya
 //                                                                      sanyasi              sanya                                             sanyasisanya
 //                                                                        sanyasi             sanya                                           sanyasisanya
 // sanyasi                                                                 sanyasi             sanyas                                        sanyasisanya
 //  sanyasi                                                                  sanyasi            sanyas                                      sanyasisanya
 //   sanyasis                                                                sanyasi             sanyasi                                   sanyasisanya
 //     sanyasisa                                                              sanyasi             sanyasi                                 sanyasisanya
 //       sanyasisa                                                             sanyasi              sanyasisa                            sanyasisanya                        
 //         sanyasisa                                                          sanyasi                 sanyasisany                      sanyasisanya
 //           sanyasisa                                                       sanyasi                    sanyasisanya                sanyasisanyas
 //              sanyasisa                                                  sanyasi                        sanyasisanyasisanyasisanyasisanyasisa
 //                 sanyasisany                                          sanyasisa                            sanyasisanyasisanyasisanyasisany
 //                    sanyasisanya                                   sanyasisan                                 sanyasisanyasisanyasisanyas
 //                       sanyasisanyasi                            sanyasisan                                       sanyasisanyasisanyas       
 //                          sanyasisannyasi                   sanyasisanya
 //                              sanyasisanyasisany          sanyasisany
 //                                  sanyasisanyasisanyasisanyasisanya
 //                                      sanyasisanyasisanyasisanya                 
 //                                           sanyasisanyasisan
                                                  




 //                                              ॐ त्र्यम्बकं यजामहे सुगन्धिं पुष्टिवर्धनम्। उर्वारुकमिव बन्धनान् मृत्योर्मुक्षीय मामृतात्॥




//                                                                                                                                .
// //  ________          .         .                        .       ________   _____ _____            ___           .        ___________      .
// // |                 / \        |\     |   \     /      / \     |                |                |    \        / \            |          / \
// // |                /   \       | \    |    \   /      /   \    |                |                |     |      /   \           |         /   \
// // |_______        /     \      |  \   |     \ /      /     \   |________        |                |  __/      /     \          |        /     \
// //         |      /_______\     |   \  |      |      /_______\           |       |                |  \       /_______\         |       /_______\
// //         |     /         \    |    \ |      |     /         \          |       |                |   \     /         \   \    /      /         \
// //  _______|    /           \   |     \|      |    /           \ ________|  _____|_____           |    \   /           \   \__/      /           \
                                          

#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
#define ll long long
#define int ll
#define endl "\n"
#define sp " "
#define pb push_back
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define sz size()
#define vi vector<int>
#define vvi vector<vector<int>>
#define pi pair<int,int>
#define vpi vector<pi>
#define mii map<int,int>
#define umii unordered_map<int,int>
#define pqi priority_queue<int>
#define pqig priority_queue<int,vi,greater<int>>
#define pqpii prority_queue<pi>
#define tp3(T) tuple<T,T,T> 
#define rep(i,a,b) for (int i = a; i < b; ++i)
#define _rep(i,a,b) for (int i = a; i <= b; ++i)
#define all(x) x.begin(),x.end()
#define rall(x) x.rbegin(),x.rend()
#define srt(a) sort(all(a))
#define unique(a) a.resize(unique(all(a))-a.begin())
#define mx_ele(a) *max_element(all(a))
#define mn_ele(a) *min_element(all(a))
#define _down(x) (int)floor(1.0*x)
#define debug(a) cout << #a << " = " << a << endl;
#define debug2(a,b) cout<<#a<<" = "<<a<<' '<<#b<<" = "<<b<<endl;
#define debugx(a, idx) cout << #a << "[" << idx << "] = " << a[idx] << endl;
#define debugpii(a) cout<<#a<<" = "<<a.first<<", "<<a.second<<endl;
#define debugarr(a, x) cout<<#a<<": "; for(int i = 0; i < x; i++) cout << a[i] << ' '; cout << endl;
#define debugarr2(a, n, m) cout<<#a<<": \n";for(int i=0;i<n;i++){for(int j=0;j<m;j++)cout<<a[i][j]<<' ';cout<<'\n';}
#define debugvec(a) cout<<#a<<": "; for(int i = 0; i < a.size(); i++) cout << a[i] << ' '; cout << endl;
#define indexed_set tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update>
#define indexed_multiset tree<int,null_type,less_equal<int>,rb_tree_tag,tree_order_statistics_node_update>  
#define ifyn  if(temp==0) cout<<"NO"<<endl;else cout<<"YES"<<endl;
const int M=1e9+7;
 
int modM( int n, int m ) { return (  (n % M) * (m % M) ) % M; }
int modA( int n, int m ) { return ( (n % M) + (m % M) ) % M; }
int modS( int n, int m ) { return ( ( (n % M) - (m % M) ) + M) % M; }
 
template<typename L, typename R>
ostream& operator<<(ostream& out, const pair<L, R>& p) {
    out << '(' << p.first << ',' << p.second << ')';
    return out;
}
 
template<typename T1, typename T2, typename T3>
ostream& operator<<(ostream& out, const tuple<T1, T2, T3>& tp) {
    auto &[t1, t2, t3] = tp;
    out << '(' << t1 << ',' << t2 << ',' << t3 << ')';
    return out;
}
 
template<typename T>
ostream& operator<<(ostream& out, const vector<T>& v) {
    for (auto &i : v) out << i << ' ';
    out << endl;
    return out;
}
 
template<typename T>
ostream& operator<<(ostream& out, const set<T>& v) {
    for (auto &i : v) out << i << ' ';
    out << endl;
    return out;
}
 
template<typename T>
ostream& operator<<(ostream& out, const unordered_set<T>& v) {
    for (auto &i : v) out << i << ' ';
    out << endl;
    return out;
}
 
template<typename K, typename V>
ostream& operator<<(ostream& out, const map<K, V>& m) {
    out << '[';
    for (auto &[k, v] : m) {
        out << k << ':' << v << sp;
    }
    out << "]\n";
    return out;
}
 
template<typename K, typename V>
ostream& operator<<(ostream& out, const unordered_map<K, V>& m) {
    out << '[';
    for (auto &[k, v] : m) {
        out << k << ':' << v << sp;
    }
    out << "]\n";
    return out;
}
 
struct Fenwick{
   int n;
   vector<int>bit;
   Fenwick(int a)
   {
     n=a;
     bit.resize(n+1);
   }
   void update(int ind,int val)
   {
    for(;ind<=n;ind+=(ind&(-ind)))
        bit[ind]+=val;
   }

   int query(int ind)
   {
    int res=0;
    for(;ind;ind-=(ind&(-ind)))
        res+=bit[ind];
    return res;
   }

};
 
struct node{
    int sum,pref,suf,res;
};

class SGTree{ 
   vector<node>seg;
public:
    SGTree(int n)
    {
        seg.resize(4*n);
    }
 
    void build (int ind,int low,int high,vector<int>&arr)
    {
        if(low==high)
        {
            seg[ind].sum=seg[ind].pref=seg[ind].suf=seg[ind].res=arr[low];
            return;
        }
 
        int mid= (low+high)>>1;
        build(2*ind+1,low,mid,arr);
        build(2*ind+2,mid+1,high,arr);
        seg[ind].sum=(seg[2*ind+1].sum+seg[2*ind+2].sum);
        seg[ind].pref=max(seg[2*ind+1].pref,seg[2*ind+1].sum+seg[2*ind+2].pref);
        seg[ind].suf=max(seg[2*ind+2].suf,seg[2*ind+2].sum+seg[2*ind+1].suf);
        seg[ind].res=max(max(seg[2*ind+1].res,seg[2*ind+2].res),seg[2*ind+1].suf+seg[2*ind+2].pref);

    }
 
    int query(int ind,int low,int high, int l,int r)
    {
         if(r<low||high<l)return 0;
 
         if(l<=low&&high<=r)return seg[ind].res;
 
         int mid=(low+high)>>1;
         int left=query(2*ind+1,low,mid,l,r);
         int right=query(2*ind+2,mid+1,high,l,r);
         return max(left,right);
    }
 
    void update(int ind,int low,int high,int i,int val)
    {
        if(low==high)
        {
            seg[ind].sum=seg[ind].pref=seg[ind].suf=seg[ind].res=val;
            return;
        }
 
        int mid=(low+high)>>1;
        if(i<=mid)update(2*ind+1,low,mid,i,val);
        else update(2*ind+2,mid+1,high,i,val);
        seg[ind].sum=(seg[2*ind+1].sum+seg[2*ind+2].sum);
        seg[ind].pref=max(seg[2*ind+1].pref,seg[2*ind+1].sum+seg[2*ind+2].pref);
        seg[ind].suf=max(seg[2*ind+2].suf,seg[2*ind+2].sum+seg[2*ind+1].suf);
        seg[ind].res=max(max(seg[2*ind+1].res,seg[2*ind+2].res),seg[2*ind+1].suf+seg[2*ind+2].pref);
    }
 
};

signed main()
{   
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,q;cin>>n>>q;
    vector<int>v(n);
    for (int i = 0; i < n; ++i)
    {
        cin>>v[i];
    }
    SGTree sgt(n);
    sgt.build(0,0,n-1,v);
    while(q--)
    {
        int ind,val;cin>>ind>>val;
        ind--;
        sgt.update(0,0,n-1,ind,val);
        cout<<max(sgt.query(0,0,n-1,0,n-1),0ll)<<endl;
    }
}
