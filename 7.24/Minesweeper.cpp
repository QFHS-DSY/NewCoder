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
    int n;cin>>n;
    set<int> s;
    for (int i=2;i<=300;i*=2) s.insert(i);
    if (s.find(n)!=s.end()) {
        int c=0;
        while (n) n/=2,c++;
        cout<<1<<" "<<c-1<<endl;
        for (int i=1;i<c;++i) cout<<"*";
        cout<<endl;
    } else if (n%5==0 && s.find())
    if (n==1) {
        cout<<1<<" "<<2<<endl;
        cout<<"1 *"<<endl;
    } 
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
