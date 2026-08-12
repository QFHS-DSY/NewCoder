#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define PII pair<int, int>
#define int long long
using namespace std;
using ll = long long;
using ld = long double;
const int mod = 998244353;
const int INF = 9e18;

int calc(int x, int l, int r) {
    return r/x - (l-1)/x;
}

void solve() {
    int l, r, n;
    cin>>l>>r>>n;
    int g = n;
    vector<int> prime;
    for (int i = 2; i*i <= g; i++) {
        if (g % i == 0) {
            prime.push_back(i);
            while (g%i==0) {
                g /= i;
            }
        }
    }
    int ans = 0;
    if (g > 1) prime.push_back(g);
    int s = prime.size();
    // for (int x : prime) {
    //     cout<<x<<" ";
    // }
    // cout<<endl;
    // cout<<s<<endl;
    int tot = 1ll << s;
    for (int i = 0; i < tot; i++) {
        int now = 1;
        int nt = 0;
        for (int j = 0; j < s; j++) {
            if (i >> j & 1) {
                nt++;
                now *= prime[j];
            }
        }
        if (!nt) continue;
        // cout<<now<<" ";
        // cout<<calc(now,l,r)<<endl;
        if (now != 1) {
            int ex = calc(now,l,r);
            if (nt & 1) ans += ex;
            else ans -= ex;
        }
    }

    cout<<ans+r-l+1<<endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}