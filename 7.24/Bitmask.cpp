#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define int long long
using namespace std;
using ll = long long;
using ld = long double;

int a[300010];

int cnt[35];
int n;
int dp[35][4];
void solve() {
    cin>>n;
    for (int i = 0; i < 35; i++) {
        cnt[i] = 0;
        dp[i][0] = dp[i][1] = dp[i][2] = dp[i][3] = 0;
    }
    for (int i = 1; i <= n; i++) {
        cin>>a[i];
        for (int j = 32; j >= 0; j--) {
            if (a[i] >> j & 1) cnt[j]++;
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= 32; j++) {
            if (a[i] >> j & 1 && a[i] >> (j+1) & 1) { // 11
                dp[j+1][3]++;
            }
            else if (!(a[i] >> j & 1) && a[i] >> (j+1) & 1) { // 10
                dp[j+1][2]++;
            }
            else if (a[i] >> j & 1 && !(a[i] >> (j+1) & 1)) { //01
                dp[j+1][1]++;
            }else { //00
                dp[j+1][0]++;
            }
        }
    }
    int m;
    cin>>m;
    while (m--) {
        int type, x;
        cin>>type>>x;
        if (type == 1) {
            for (int i = 0; i <= 32; i++) {
                if (x >> i & 1 && x >> (i+1) & 1) { // 11
                    continue;
                }
                else if (!(x >> i & 1) && x >> (i+1) & 1) { // 10
                    cnt[i] = 0;
                    dp[i+1][2] += dp[i+1][3];
                    dp[i+1][0] += dp[i+1][1];
                    dp[i+1][3] = 0;
                    dp[i+1][1] = 0;
                }
                else if (x >> i & 1 && !(x >> (i+1) & 1)) { // 01
                    dp[i+1][1] += dp[i+1][3];
                    dp[i+1][0] += dp[i+1][2];
                    dp[i+1][3] = 0;
                    dp[i+1][2] = 0;
                }else { // 00
                    cnt[i] = 0;
                    dp[i+1][2] = 0;
                    dp[i+1][0] = n;
                    dp[i+1][3] = 0;
                    dp[i+1][1] = 0;
                }
            }
        }else if (type == 2) {
            for (int i = 0; i <= 32; i++) {
                if (x >> i & 1 && x >> (i+1) & 1) { // 11
                    dp[i+1][1] = 0;
                    dp[i+1][0] = 0;
                    dp[i+1][3] = n;
                    dp[i+1][2] = 0;
                    cnt[i] = n;
                }
                else if (!(x >> i & 1) && x >> (i+1) & 1) { // 10
                    dp[i+1][3] += dp[i+1][1];
                    dp[i+1][2] += dp[i+1][0];
                    dp[i+1][1] = 0;
                    dp[i+1][0] = 0;
                }
                else if (x >> i & 1 && !(x >> (i+1) & 1)) { // 01
                    cnt[i] = n;
                    dp[i+1][3] += dp[i+1][2];
                    dp[i+1][1] += dp[i+1][0];
                    dp[i+1][2] = 0;
                    dp[i+1][0] = 0;
                }else { // 00
                    continue;
                }
            }
        }else if (type == 3) {
            for (int i = 0; i <= 32; i++) {
                if (x >> i & 1 && x >> (i+1) & 1) { // 11
                    swap(dp[i+1][2],dp[i+1][1]);
                    swap(dp[i+1][0],dp[i+1][3]);
                    cnt[i] = n-cnt[i];
                }
                else if (!(x >> i & 1) && x >> (i+1) & 1) { // 10
                    swap(dp[i+1][0], dp[i+1][2]);
                    swap(dp[i+1][1], dp[i+1][3]);
                }
                else if (x >> i & 1 && !(x >> (i+1) & 1)) { // 01
                    swap(dp[i+1][0], dp[i+1][1]);
                    swap(dp[i+1][2], dp[i+1][3]);
                    cnt[i] = n-cnt[i];
                }else { // 00
                    continue;
                }
            }
        }
        int ans = 0;
        for (int i = 0; i <= 32; i++) {
            ans += cnt[i];
            //cout<<cnt[i]<<" "<<dp[i][3]<<endl;
            ans -= dp[i][3];
        }
        cout<<ans<<endl;
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(8);
    int T = 1;
    //cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
