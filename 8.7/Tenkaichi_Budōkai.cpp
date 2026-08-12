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

struct Seg
{
    int n;
    vector<int> tr;

    Seg(vector<int> a)
    {
        n=a.size();
        tr.resize(n*4);
        auto build=[&](auto&& self,int u,int l,int r) -> void {
            if (l+1==r) {
                tr[u]=a[l];
                return;
            }
            int m=(l+r)/2;
            self(self,u*2,l,m),self(self,u*2+1,m,r);
            tr[u]=max(tr[u*2],tr[u*2+1]);
        };
        build(build,1,0,n);
    }

    int qry(int u,int l,int r,int x,int v)
    {
        if (l>=x || tr[u]<=v) return -1;
        if (l+1==r) return l;
        int m=(l+r)/2,res=qry(u*2+1,m,r,x,v);
        if (res==-1) res=qry(u*2,l,m,x,v);
        return res;
    }

    int qry(int x,int v)
    {
        return qry(1,0,n,x,v);
    }
};

inline void solve()
{
    int n,x;cin>>n>>x;
    vector<int> p(n),q(n);
    vector<int> a(n+1),b(n+1);
    for (int i=0;i<n;++i) cin>>p[i],a[p[i]]=i;
    for (int i=0;i<n;++i) cin>>q[i],b[q[i]]=i;

    for (int i=1;i<=n;++i)
        if (a[i]>a[x] && b[i]>b[x]) {
            cout<<"NO"<<endl;
            return;
        }

    vector<int> c(n),d(n);
    for (int i=0;i<n;++i) c[i]=b[p[i]],d[i]=a[q[i]];
    Seg s1(c),s2(d);

    int l=a[x],r=b[x];
    vector<int> ans;
    while ((int)ans.size()<n-1) {
        int i=s1.qry(l,r);
        if (i!=-1) {
            ans.push_back(p[i]);
            l=i;
            continue;
        }
        int j=s2.qry(r,l);
        if (j==-1) {
            cout<<"NO"<<endl;
            return;
        }
        ans.push_back(q[j]);
        r=j;
    }

    reverse(ans.begin(),ans.end());
    cout<<"YES"<<endl;
    for (int i=0;i<n-1;++i) cout<<ans[i]<<" \n"[i==n-2];
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    solve();

    return 0;
}
