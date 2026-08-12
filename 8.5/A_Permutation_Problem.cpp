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

inline void solve()
{
    int n;cin>>n;
    vector<int> a(n+1);
    for (int i=1;i<=n;++i) cin>>a[i];

    int vis[5];
    for (int i=1;i<=4;++i) {
        memset(vis,0,sizeof(vis));
        vis[i]=1;
        for (int j=1;j<=4;++j) {
            if (vis[j]) continue;
            for (int k=1;k<=4;++k) {
                if (vis[k]) continue;
                for (int p=1;p<=4;++p) {
                    if (vis[p]) continue;
                    cout<<i<<" "<<j<<" "<<k<<" "<<p<<endl;
                    
                }
            }
        }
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
