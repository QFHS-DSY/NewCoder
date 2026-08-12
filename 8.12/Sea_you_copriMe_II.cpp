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

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int n,q,l,r,m=0;cin>>n>>q;
    vector<int> a(n+1);
    for (int i=1;i<=n;++i) cin>>a[i],m=max(m,a[i]);

    vector<int> mu(m+1),spf(m+1),p;
    mu[1]=1;
    for (int i=2;i<=m;++i) {
        if (!spf[i]) spf[i]=i,p.push_back(i),mu[i]=-1;
        for (auto x : p) {
            if (x>spf[i]||i*x>m) break;
            spf[i*x]=x;
            if (i%x) mu[i*x]=-mu[i];
            else mu[i*x]=0;
        }
    }

    vector<vector<int>> g(m+1);
    for (int i=1;i<=n;++i) {
        int x=a[i];
        if (g[x].size()) continue;
        g[x].push_back(1);
        int z=x;
        while (z>1) {
            int y=spf[z],k=g[x].size();
            for (int j=0;j<k;++j) g[x].push_back(g[x][j]*y);
            while (z%y==0) z/=y;
        }
    }

    vector<ll> c(m+1),s(m+1);
    auto add = [&](int i,int v) -> void {
        for (auto x : g[a[i]]) c[x]+=v,s[x]+=v*i;
    };
    auto ask = [&](int i) -> PII {
        ll x=0,y=0;
        for (auto d : g[a[i]]) x+=mu[d]*c[d],y+=mu[d]*s[d];
        return {x,y};
    };

    int op=0,u=0,v=0,w=0,k=0,sm=0;
    auto put = [&](int x) -> bool {
        auto [d,z]=ask(x);
        if (!op) {
            if (d==1) op=1,u=x,v=z;
            else if (d>1) op=2,u=x,k=d,sm=z;
        }
        else if (op==1) {
            int p=gcd(a[x],a[u])==1;
            int q=gcd(a[x],a[v])==1;
            if (d>p+q) return false;
            if (p && q) op=3,w=x;
            else if (p || q) {
                int y=p ? u : v,z=p ? v : u;
                op=2,u=y,k=2,sm=z+x;
            }
        }
        else if (op==2) {
            int p=gcd(a[x],a[u])==1;
            if (d>p) return false;
            if (p) ++k,sm+=x;
        }
        else if (d) return false;
        add(x,1);
        return true;
    };
    auto del = [&](int x) -> void {
        add(x,-1);
        if (op==1) {
            if (x==u||x==v) op=0;
        } else if (op==2) {
            if (x==u) op=0;
            else if (gcd(a[x],a[u])==1) {
                --k,sm-=x;
                if (k==1) op=1,v=sm;
            }
        } else if (op==3&&(x==u||x==v||x==w)) {
            if (x==u) u=v,v=w;
            else if (x==v) v=w;
            op=1;
        }
    };

    vector<int> b(n+1,n+1),lst(n+1);
    vector<ll> pre(n+1);
    r=0;
    for (l=1;l<=n;++l) {
        while (r<n && put(r+1)) ++r;
        if (r<n) b[l]=r+1;
        if (l<=r) del(l);
    }
    for (int i=1,j=0;i<=n;++i) {
        pre[i]=pre[i-1]+b[i];
        while (j<n && b[j+1]<=i) ++j;
        lst[i]=j;
    }

    while (q--) {
        cin>>l>>r;
        int k=lst[r];
        if (k<l) cout<<0<<endl;
        else cout<<(k-l+1)*(r+1)-pre[k]+pre[l-1]<<endl;
    }

    return 0;
}
