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

constexpr int MOD=998244353;
constexpr int MAXN=2000000;
vector<ll> f(MAXN+20,1),inv(MAXN+20,1);

ll ksm(ll b,ll e)
{
    ll res=1;
    b%=MOD;
    while (e) {
        if (e&1) res=res*b%MOD;
        b=b*b%MOD;
        e>>=1;
    }
    return res;
}

inline void solve() {
    int n,m,c,a,b;cin>>n>>m>>c>>a>>b;
    if (m<n || (m-n)%c!=0) {cout<<0<<endl; return;}

    int x=(m-n)/c,y=m-x;
    if (x>m) {cout<<0<<endl; return;}
    ll ways=n*f[m-1]%MOD*inv[x]%MOD*inv[y]%MOD;
    ll invb=ksm(b,MOD-2);
    ll p=a*invb%MOD,q=(b-a)*invb%MOD;
    ll ans=ways*ksm(p,x)%MOD*ksm(q,y)%MOD;
    cout<<ans<<endl;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    for (int i=1;i<=MAXN;++i) f[i]=f[i-1]*i%MOD;
    inv[MAXN]=ksm(f[MAXN],MOD-2);
    for (int i=MAXN;i>=1;--i) inv[i-1]=inv[i]*i%MOD;

    int T;cin>>T;
    while (T--) solve();

    return 0;
}
