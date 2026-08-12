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
    int n,tot=0;cin>>n;
    vector<int> a(n),b(31,0);
    for (int i=0;i<n;++i) {
        cin>>a[i];
        tot^=a[i];
    }

    for (int i=0;i<n;++i) a[i]&=(~tot);
    for (int j=0;j<n;++j) {
        int x=a[j];
        for (int i=30;i>=0;--i) {
            if (!(x&(1<<i))) continue;
            if (b[i]==0) {
                b[i]=x;
                break;
            }
            x^=b[i];
        }
    }

    int mx=0;
    for (int i=30;i>=0;--i) {
        if (b[i] && (mx^b[i])>mx) mx^=b[i];
    }

    cout<<tot+2*mx<<endl;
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
