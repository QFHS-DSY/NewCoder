#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define PII pair<int, int>
#define int long long
using namespace std;
using ll=long long;
using ld=long double;

inline void solve()
{
    int n;cin>>n;
    vector<int> a(n);
    for (int i=0;i<n;++i) cin>>a[i];

    auto nxt=[&](int x,int m,int p) -> int {
        int f=x&~m;
        int v=(p&m)|f;
        int d=v^p;
        if (!d) return p;

        d|=d>>1;
        d|=d>>2;
        d|=d>>4;
        d|=d>>8;
        d|=d>>16;
        int h=(d+1)>>1;
        if (v&h) return (p&~d)|(f&d);

        int t=m&~p&~d;
        if (!t) return -1;
        int b=t&-t;
        return (p&~(2*b-1))|b|(f&(b-1));
    };

    int ans=0;
    for (int w=29;w>=0;--w) {
        int m=ans|((1LL<<w)-1),p=0;
        for (int x:a) {
            p=nxt(x,m,p);
            if (p<0) {ans|=(1LL<<w); break;}
        }
    }
        
    cout<<ans<<endl;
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
