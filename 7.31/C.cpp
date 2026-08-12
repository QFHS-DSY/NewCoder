#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define PII pair<int, int>
#define INF 0x3f3f3f3f
#define LLINF 0x3f3f3f3f3f3f3f3fLL
// #define int long long
using namespace std;
using ll=long long;
using ld=long double;

using A=array<int,3>;
vector<A> f(int n) {
    if(n==8) return{{0,1,2},{1,2,4},{2,3,6},{3,5,0},{4,7,3},{5,4,1},{6,0,7},{7,6,5}};
    int m=n+1,s=m/3;
    vector<A>v;
    if(m%3) {
        for(int i=1;i<m;i++) v.push_back({i-1,(2*i-1)%m,(3*i-1)%m});
        return v;
    }
    for(int i=0,j;i<s;i++) {
        j=(i+1)%s;
        v.push_back({3*i,3*j,3*((i+j)%s)+1});
    }
    for(int i=0,j;i<s;i++) {
        j=(i+1)%s;
        v.push_back({3*i+1,3*j+1,3*((i+j+1)%s)});
    }
    for(auto [x,y,z] : f(s-1)) v.push_back({3*x+2,3*y+2,3*z+2});
    return v;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);
    
    int n;cin>>n;
    if(n&1 || n==2) {cout<<-1<<endl; return 0;}
    auto v=f(n);
    vector<A> l,h;
    for(auto e : v) {
        if (e[0]+e[1]+1<n) l.push_back(e); 
        else h.push_back(e);
    }
    for(int k=0;k<3;k++) {
        for(int i=0;i<l.size();i++) {
            if(i) cout<<" ";
            cout<<l[i][k]<<" "<<h[i][k];
        }
        cout<<endl;
    }
}
