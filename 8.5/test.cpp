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

const int MAXN=1e6+10;
const int MOD=998244353;
int fa[MAXN],siz[MAXN],cnt[MAXN],pos[MAXN];

int find(int x) {
    return fa[x]==x?x:fa[x]=find(fa[x]);
}

inline void solve()
{
    int n;cin>>n;
    for (int i=1,x;i<=n;++i) {
        cin>>x;
        pos[x]=i,fa[i]=i,siz[i]=1,cnt[i]=0;
    }

    ll ans=1;
    for (int x=n;x>=1;--x) {
        int i=pos[x],u=find(i);
        ans=ans*(siz[u]-cnt[u])%MOD;
        cnt[u]++;

        if (i==1 || i==n) continue;
        u=find(i-1);
        int v=find(i+1);
        if (u==v || cnt[u]==siz[u] || cnt[v]==siz[v]) continue;
        if (siz[u]<siz[v]) swap(u,v);
        fa[v]=u;
        siz[u]+=siz[v];
        cnt[u]+=cnt[v];
    }
    cout<<ans<<endl;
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
