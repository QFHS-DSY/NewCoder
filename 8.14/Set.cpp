#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define INF 0x3f3f3f3f
#define LLINF 0x3f3f3f3f3f3f3f3fLL
// #define int long long
using namespace std;
using PII=pair<int,int>;
using ll=long long;
using ld=long double;
using ull=unsigned long long;
using i128=__int128_t;

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int n,cnt=0,mxe=0,mxo=0;cin>>n;
    vector<int> a(n+1);
    for (int i=1;i<=n;++i) {
        cin>>a[i];
        if (!(a[i]&1)) mxe=max(mxe,a[i]);
        else mxo=max(mxo,a[i]),cnt++;
    }

    int mx=max(mxe,mxo);
    if (cnt&1) cout<<(mx+1)/2<<endl;
    else cout<<mx/2<<endl;
    return 0;
}
