#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define PII pair<int,int>
#define INF 0x3f3f3f3f
#define LLINF 0x3f3f3f3f3f3f3f3fLL
// #define int long long
using namespace std;
using ll=long long;
using ld=long double;

struct e{
    int to,w;
};

inline void solve()
{
    int n;
    cin>>n;

    vector<vector<e>> g(n+1);
    int mx=0;
    for(int i=1;i<n;i++){
        int u,v,w;
        cin>>u>>v>>w;
        g[u].push_back({v,w});
        g[v].push_back({u,w});
        mx=max(mx,w);
    }

    int lim=2*mx,USINF=60000;
    vector<int> fa(n+1,0),order;
    vector<int> st;
    order.reserve(n);
    st.push_back(1);
    fa[1]=-1;

    while(!st.empty()){
        int u=st.back();
        st.pop_back();
        order.push_back(u);
        for(auto [v,w]:g[u]){
            if(v==fa[u]) continue;
            fa[v]=u;
            st.push_back(v);
        }
    }

    vector<vector<int>> dp(n+1);
    vector<int> ans(n+1,0);
    for(int idx=n-1;idx>=0;idx--){
        int u=order[idx];
        vector<int> cur(lim+1);
        for(int x=0;x<=lim;x++)
            cur[x]=(int)x;

        for(auto [v,w]:g[u]){
            if(fa[v]!=u) continue;
            for(int x=0;x<=lim;x++){
                int best=USINF;
                if(x>=w) best=min(best,dp[v][x-w]);
                if(x+w<=lim) best=min(best,dp[v][x+w]);
                cur[x]=max(cur[x],best);
            }
            vector<int>().swap(dp[v]);
        }

        int best=INF;
        for(int x=0;x<=lim;x++)
            best=min(best,(int)cur[x]);
        ans[u]=best;
        dp[u]=std::move(cur);
    }

    for(int i=1;i<=n;i++){
        if(i>1) cout<<' ';
        cout<<ans[i];
    }
    cout<<endl;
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
