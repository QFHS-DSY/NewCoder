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

    ll ans=1,n,m;cin>>n>>m;
    if (n==1) {
        ans=3;
        ans=ans*ksm(2,m-1)%MOD;
    } else if (m==1) {
        ans=3;
        ans=ans*ksm(2,n-1)%MOD;
    } else ans=ans*ksm(2,m+n-3)%MOD*ksm(3,((m-1)*(n-1)+1)%MOD)%MOD;

    cout<<ans<<endl;
    return 0;
}
