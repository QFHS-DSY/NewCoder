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

constexpr int N=1e7+10;
constexpr int MOD=998244353;
int primes[N],spf[N],cnt[N],cp;

ll g(int x) {
    if (x==1) return 1ll;
    else if (cnt[x]==1) return 1ll;
    else return primes[cnt[x]-1];
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int n,c;cin>>n>>c;
    for (int i=2;i<=n;i++) {
        if (!spf[i]) {
            spf[i]=i;
            cnt[i] = 1;
            primes[++cp]=i;
        }
        for (int j=1;j<=cp && 1ll*primes[j]*i<=n;j++) {
            spf[i*primes[j]]=primes[j];
            cnt[i*primes[j]]=cnt[i]+1;
            if (i%primes[j]==0) break;
        }
    }

    ll ans=0,mi=c;
    for (int i=1;i<=n;++i) {
        ans+=g(i)*mi%MOD;
        //cout<<g(i)<<endl;
        ans%=MOD;
        mi=mi*c%MOD;
    }
    cout<<ans<<endl;

    return 0;
}
