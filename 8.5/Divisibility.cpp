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

inline void solve()
{
    int n,m,k;cin>>n>>m>>k;
    vector<vector<int>> g(n+1);
    for (int i=1,u,v;i<=m;++i) {
        cin>>u>>v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }

    vector<array<int,2>> dis(n+1,{INF,INF}); //0为偶数，1为奇数
    queue<PII> q;
    dis[1][0]=0;
    q.emplace(1,0);
    while (!q.empty()) {
        auto [u,p]=q.front();q.pop();
        for (int v : g[u]) {
            if (dis[v][1-p]!=INF) continue;
            dis[v][1-p]=dis[u][p]+1;
            q.emplace(v,1-p);
        }
    }

    for (int i=1;i<=n;++i) {
        ll ans=LLINF;
        for (int j=0;j<2;++j) {
            if (dis[i][j]==INF) continue;
            int cnt=(dis[i][j]+k-1)/k;
            if (k%2==0) {if (j==1) continue;}
            else if (cnt%2!=j) cnt++;
            ans=min(ans,cnt*k);
        }
        if (ans==LLINF) cout<<-1<<" ";
        else cout<<ans<<" ";
    }
    cout<<endl;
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
