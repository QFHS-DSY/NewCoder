#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define PII pair<int, int>
#define INF 0x3f3f3f3f
#define LLINF 0x3f3f3f3f3f3f3f3fLL
#define int long long
using namespace std;
using ll=long long;
using ld=long double;

int dx[4]={-1,0,1,0},dy[4]={0,1,0,-1};

inline void solve()
{
    int n,m,q,x,y;cin>>n>>m;
    vector<vector<int>> g(n+1,vector<int>(m+1)),f(n+1,vector<int>(m+1,-1));
    //0为先手输，1为后手输，2为都行
    for (int i=1;i<=n;++i) {
        for (int j=1;j<=m;++j) {
            cin>>g[i][j];
        }
    }

    auto dfs1=[&](auto&& self,int a,int b) -> void {
        for (int i=0;i<4;++i) {
            int ca=a+dx[i],cb=b+dy[i];
            if (ca<1 || ca>n || cb<1 || cb>m) continue;
            if (g[ca][cb]>g[a][b]) {
                self(self,ca,cb);
                if (f[ca][cb]==0) {
                    if (f[a][b]==-1) f[a][b]=1;
                    else if (f[a][b]==0) f[a][b]=1;
                } else if (f[ca][cb]==1) {
                    if (f[a][b]==-1) f[a][b]=0;
                    else if (f[a][b]==1) f[a][b]=1;
                }
            }
        }

        if (f[a][b]==-1) f[a][b]=0;
    };

    for (int i=1;i<=n;++i) {
        for (int j=1;j<=m;++j) {
            if (f[i][j]==-1) dfs1(dfs1,i,j);
        }
    }

    cin>>q;
    while (q--) {
        cin>>x>>y;
        if (f[x][y]==1) cout<<"First"<<endl;
        else if (f[x][y]==0) cout<<"Second"<<endl;
    }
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
