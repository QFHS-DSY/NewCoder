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

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int n;cin>>n;
    string s;
    getline(cin,s);
    vector<vector<string>> a(n);
    vector<string> ans(n);
    for (int i=0;i<n;++i) {
        getline(cin,s);
        stringstream ss(s);
        while (ss>>s) a[i].push_back(s);
        for (string x : a[i]) ans[i]+=x[0];
    }

    vector<int> p(n),vis(n,0);
    int tot=0;
    while (tot<n) {
        map<string,int> cnt;
        for (string x : ans) cnt[x]++;
        for (int i=0;i<n;++i)
            if (!vis[i] && cnt[ans[i]]==1) vis[i]=1,tot++;
        for (int i=0;i<n;++i) {
            if (vis[i]) continue;
            p[i]++;
            ans[i].clear();
            for (int j=0;j<a[i].size();++j) {
                if (j<p[i]) ans[i]+=a[i][j];
                else ans[i]+=a[i][j][0];
            }
        }
    }

    for (string x : ans) cout<<x<<endl;
    return 0;
}
