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

struct e {int l,r,mi,mx,f;};

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int n;cin>>n;
    vector<int> a(n),d(n+1);
    for (auto& x : a) cin>>x;

    auto add=[&](int l,int r,int x) {
        d[l]+=x,d[r+1]-=x;
    };
    
    vector<e> st;
    for (int i=0;i<n;i++) {
        st.emplace_back(i,i,a[i],a[i],0);

        while (st.size()>=2) {
            e y=st.back(),x=st[st.size()-2];

            int f=0;
            if (x.mx+1==y.mi) f=1;
            else if (y.mx+1==x.mi) f=-1;
            else break;

            if (x.f==f) add(x.l,x.r,x.l-x.r);
            if (y.f==f) add(y.l,y.r,y.l-y.r);

            e z={x.l,y.r,min(x.mi,y.mi),max(x.mx,y.mx),f};
            add(z.l,z.r,z.r-z.l);

            st.pop_back(),st.pop_back();
            st.emplace_back(z);
        }
    }

    if (st.size()!=1) {cout<<-1<<endl;return 0;}

    int ans=0,sum=0;
    for (int i=0;i<n;i++) {
        sum+=d[i];
        ans=max(ans,sum);
    }
    cout<<ans<<endl;
    return 0;
}
