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

constexpr int MAXN=5005;
int n,m;

inline void solve()
{
    cin>>n>>m;
    vector<vector<int>> g(n+5,vector<int>(m+5,0));
    vector<vector<int>> f(n+5,vector<int>(m+5,0));
    vector<vector<int>> ff(n+5,vector<int>(m+5,0));
    for (int i=1;i<=n;++i) 
        for (int j=1;j<=m;++j) cin>>g[i][j];

    if (n==1 && m==1) {cout<<0<<endl; return;}
    else if (n==1) {
        int x=g[1][1];
        for (int i=2;i<=m;++i) if(g[1][i]!=x) {cout<<-1<<endl;return;}
        cout<<0<<endl; 
    } else if (m==1) {
        int x=g[1][1];
        for (int i=2;i<=n;++i) if(g[i][1]!=x) {cout<<-1<<endl;return;}
        cout<<0<<endl; 
    }
    
    // vector<int> a(n+m+1);  
    // for (int i=2;i<=n+m;++i) {
    //     int cnt=0;
    //     for (int j=max(1,i-m);i-j>=1&&j<=n;++j) {
    //         cnt+=g[j][i-j];
    //     }
    //     a[i]=cnt;
    //     //cout<<a[i]<<" ";
    // }

    int res=g[1][2]+g[2][1]-g[1][1];
    for (int i=1;i<=n;++i) {
        for (int j=1;j<=m;++j) {
            f[i][j]=res-g[i][j];
            if (f[i][j]<0) {cout<<-1<<endl; return;}
        } 
    }

    for (int i=1;i<=n;++i) {
        for (int j=1;j<=m;++j) {
            cout<<f[i][j]<<" ";
        } 
        cout<<endl;
    }
    for (int i=2;i<n+m;++i) {
        for (int j=max(1,i-m);i-j>=1&&j<=n;++j) {
            if (i-j+1<=m) f[j][i-j]-=f[j][i-j+1],f[j][i-j+1]=0;
            if (j+1<=n) {
                if (f[j][i-j]>f[j+1][i-j]) {cout<<-1<<endl; return;}
                else f[j+1][i-j]-=f[j][i-j],f[j][i-j]=0;
            } else {
                if (f[j][i-j]!=0) {cout<<100<<endl; return;}
            }
        }
        
        for (int i=1;i<=n;++i) {
            for (int j=1;j<=m;++j) {
                cout<<f[i][j]<<" ";
            } 
            cout<<endl;
        }
        //cout<<a[i]<<" ";
    }
    cout<<res<<endl;
    // for (int i=2;2*i<n+m+2;++i) {
    //     //cout<<a[i]<<" "<<a[n+m+2-i]<<endl;
    //     if (a[i]!=a[n+m+2-i]) {cout<<-1<<endl; return;}
    //     if (res*min(i,min(n,m))!=a[i]+add) {cout<<-1<<endl; return;}
    // }
    // if ((n+m)%2==0) if (a[])
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int T;
    cin>>T;
    while(T--)
        solve();

    return 0;
}
