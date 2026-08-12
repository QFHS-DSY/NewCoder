#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define int long long
using namespace std;
using ll = long long;
using ld = long double;
int n, m;
int mp[100][100];
const int mod = 998244353;
int ans;

int dx[] = {0,0,1,-1};
int dy[] = {1,-1,0,0};

bool chk(int x, int y) {
    if (x < 1 || y < 1 || x > n || y > m) return false;
    return true;
}

bool chk() {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            for (int k = 0; k < 4; k++) {
                int nx = i+dx[k];
                int ny = j+dy[k];
                if (chk(nx,ny)) {
                    if (mp[i][j] == mp[nx][ny]) return false;
                }
            }
        }
    }
    return true;
}

void dfs(int x, int y) {
    if (y == m+1) {
        y = 1;
        x++;
    }
    if (x == n+1) {
        if (chk()) {
            // for (int i = 1; i <= n; i++) {
            //     for (int j = 1; j <= m; j++) {
            //         cout<<mp[i][j]<<" ";
            //     }
            //     cout<<endl;
            // }
            // cout<<endl;
            ans++;
        }
        return;
    }
    for (int i = 0; i <= 2; i++) {
        mp[x][y] = i;
        dfs(x,y+1);
    }
}
int res[100][100];
void solve() {
    int x=2,y=8;
    //cin>>x>>y;
    for (int i = 1; i <= x; i++) {
        for (int j = 1; j <= y; j++) {
            ans = 0;
            n = i;
            m = j;
            dfs(1,1);
            res[i][j] = ans;
        }
    }
    for (int i = 1; i <= x; i++) {
        for (int j = 1; j <= y; j++) {
            cout<<i<<" "<<j<<": "<<res[i][j]<<endl;
        }
        cout<<res[i][2]-res[i][1]<<endl;
    }

}


signed main() {
    freopen("out.txt","w",stdout);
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