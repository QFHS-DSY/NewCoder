#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define INF 0x3f3f3f3f
#define LLINF 0x3f3f3f3f3f3f3f3fLL
#define int long long
using namespace std;
using PII=pair<int,int>;
using ll=long long;
using ld=long double;
using ull=unsigned long long;
using i128=__int128_t;

inline void solve()
{
    ll n;cin>>n;
    vector<int> a(2*n+1);
    map<int,int> mp;
    for (int i=1;i<=2*n;++i) cin>>a[i],mp[a[i]]++;
    sort(a.begin()+1,a.end());
    unique()

    ll ans=0;
    for (int i=1;i<2*n;i+=2) ans+=a[i+1]-a[i]-1;
    cout<<ans+2<<endl;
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
