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

const int N = 2e5;
int spf[N+10];
int primes[N+10], tot;

void init() {
    for (int i = 2; i <= N; i++) {
        if (!spf[i]) {
            spf[i] = i;
            primes[++tot] = i;
        }
        for (int j = 1; j <= tot && 1ll*i*primes[j] <=N; j++) {
            spf[i*primes[j]] = primes[j];
            if (i%primes[j] == 0) break;
        }
    }
}

inline void solve()
{
    int n;cin>>n;
    if (spf[n-1]!=n-1) {
        for (int i=1;i<=n;++i) cout<<i<<" ";
        cout<<endl;
        return; 
    } else cout<<-1<<endl;

}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    init();

    int T;
    cin>>T;
    while(T--)
        solve();

    return 0;
}
