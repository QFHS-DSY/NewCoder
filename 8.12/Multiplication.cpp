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

    ll a,b,c;cin>>a>>b>>c;
    string a1="1",a2="1",b1="9",b2="9";
    for (int i=1;i<max(a,b);++i) {
        a1+="0",a2+="0";
        b1+="9",b2+="9";
    }
    a1+="1",a2+="1",b1+="9",b2+="0";
    cout<<a1<<' '<<b1<<' '<<a2<<' '<<b2<<endl;
    return 0;
}
