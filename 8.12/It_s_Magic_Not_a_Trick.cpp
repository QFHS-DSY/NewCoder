#pragma optimize("O3")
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
using i128=__int128_t;

constexpr ll MOD=998244353;

inline void solve()
{
    ll n,x;cin>>n>>x;
    i128 cnt=0,sum=0;
    vector<i128> a(n);
    for (int i=0,y;i<n;++i) {
        cin>>y,(sum+=y)%=MOD,a[i]=y;
        cnt+=a[i]/x,a[i]%=x;
    }
    if (x==1) {cout<<(ll)sum<<endl; return;}

    sort(a.begin(),a.end(),greater());
    for (int i=0;i<n;++i) {
        if (cnt+a[i]>=x-1) cnt-=x-1-a[i],a[i]=0;
        else break;
    }
    
    i128 ans=0;
    for (int i=0;i<n;++i) ans=(ans+a[i])%MOD;
    ans=(ans+cnt%(x-1))%MOD;
    cout<<(ll)ans<<endl;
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
