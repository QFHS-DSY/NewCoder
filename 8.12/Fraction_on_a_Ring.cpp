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
using i128=__int128_t;

constexpr ll MOD=998244353;

i128 qpow(i128 b,i128 e,i128 p) {
    i128 res=1;
    b%=p;
    while (e) {
        if (e&1) (res*=b)%=p;
        e>>=1,(b*=b)%=p;
    }
    return res;
}

inline void solve()
{
    ll n,p,ans=0;cin>>n>>p;
    for (i128 a=1;a<n;++a) {
        for (i128 b=a+1;b<=n;++b) {
            i128 x=a*p,y=b*(a*qpow(b,p-2,p)%p);
            if (x>y) {cout<<(ll)a<<' '<<(ll)b<<' '<<(ll)(a*qpow(b,p-2,p)%p)<<endl; ans++;}
        }
    }
    cout<<ans<<endl;
}

signed main()
{
    freopen("in.txt","r",stdin);
    freopen("out.txt","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int T;
    cin>>T;
    while(T--)
        solve();

    return 0;
}
