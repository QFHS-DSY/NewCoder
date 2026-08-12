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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;cin>>n;
    vector<ll> a(n);
    ll sum=0;
    for (int i=0;i<n;i++) cin>>a[i],sum+=a[i];

    ll half=sum/2;
    vector<bool> dp(half+1,0);
    dp[0]=1;

    for (ll x : a) {
        for (ll j=half;j>=x;j--) {
            if (dp[j-x]) dp[j]=1;
        }
    }

    for (ll s=half;s>=0;s--) {
        if (dp[s]) {
            cout<<sum-2*s<<endl;
            break;
        }
    }

    return 0;
}
