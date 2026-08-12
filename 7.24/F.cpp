#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define MODII pair<int, int>
#define INF 0x3f3f3f3f
#define LLINF 0x3f3f3f3f3f3f3f3fLL
// #define int long long
using namespace std;
using ll=long long;
using ld=long double;

constexpr ll MOD=998244353;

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

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    ll n,m;cin>>n>>m;
    if (n==1) {
        cout<<3*ksm(2,m-1)%MOD<<endl;
        return 0;
    } else if (n==2) {
        cout<<2*ksm(3,m)<<endl;
        return 0;
    }

    ll s=1ll<<(n-2);
    vector<vector<int>> a(s,vector<int>(n));
    for (int x=0;x<s;++x) {
        a[x][0]=0,a[x][1]=1;
        for (int i=2;i<n;++i) {
            int y=a[x][i-1],b=x>>(i-2)&1;
            if (y==0) a[x][i]=b+1;
            else if (y==1) {
                if (b) a[x][i]=2;
                else a[x][i]=0;
            } else a[x][i]=b;
        }
    }

    vector<vector<ll>> t(s, vector<ll>(s));
    int p[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};

    for (int i=0;i<s;++i)
        for (int j=0;j<s;++j)
            for (auto& q : p) {
                int f=1;
                for (int r=0;r<n;++r) if (a[i][r]==q[a[j][r]]) f=0;
                t[i][j]+=f;
            }

    auto mm = [&](vector<vector<ll>> x,vector<vector<ll>> y) {
        vector<vector<ll>> z(s,vector<ll>(s));
        for (int i=0;i<s;++i)
            for (int k=0;k<s;++k)
                if (x[i][k])
                    for (int j=0;j<s;++j)
                        z[i][j]=(z[i][j]+x[i][k]*y[k][j])%MOD;
        return z;
    };

    auto vm = [&](vector<ll> x,vector<vector<ll>> y) {
        vector<ll> z(s);
        for (int i=0;i<s;++i)
            if (x[i])
                for (int j=0;j<s;++j)
                    z[j]=(z[j]+x[i]*y[i][j])%MOD;
        return z;
    };

    vector<ll> d(s,6);
    m--;
    while (m) {
        if (m&1) d=vm(d,t);
        m>>=1;
        t=mm(t,t);
    }
    

    ll ans=0;
    for (ll x : d) ans=(ans+x)%MOD;
    cout<<ans<<endl;
    return 0;
}
