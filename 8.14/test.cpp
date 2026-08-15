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

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int n;cin>>n;
    string s;
    while (n) {
        if (n&1) s+="1";
        else s+="0";
        n>>=1;
    }
    reverse(s.begin(),s.end());
    cout<<s<<endl;
    return 0;
}
