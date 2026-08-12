#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define int long long
using namespace std;
using ll=long long;
using ld=long double;
const int N = 5010;
const int mod = 1e9+7;

int n, m;
void solve() {
    cin>>n>>m;
    vector<vector<int>> a(n+10,vector<int>(m+10,0));
    vector<vector<int>> b(n+10,vector<int>(m+10,0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin>>a[i][j];
        }
    }
    int tar = a[1][2]+a[2][1]-a[1][1];
    if (tar < a[1][1]) {
        cout<<-1<<endl;
        return;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            b[i][j] = tar-a[i][j];
            if (b[i][j] < 0) {
                cout<<-1<<endl;
                return;
            }
        }
    }
    vector<vector<int>> tmp = b;
    int ffi = 1;
    for (int tot = 2; tot < m+n; tot++) {
        for (int i = 1; i <= n; i++) {
            int j=tot-i;
            if (j < 1 || j > m) continue;
            ffi = i;
            b[i][j]-=tmp[i][j+1],tmp[i][j+1]=0;
            if (b[i][j] < 0) {
                cout<<-1<<endl;
                // cout<<"++"<<endl;
                // cout<<i<<" "<<j<<endl;
                return;
            }
            tmp[i+1][j] -= b[i][j],b[i][j]=0;
            if (tmp[i+1][j] < 0) {
                cout<<-1<<endl;
                // cout<<"**"<<endl;
                // cout<<i<<" "<<j<<endl;
                return;
            }
        }
        if (tmp[ffi+1][tot-ffi] != 0) {
            cout<<-1<<endl;
            // cout<<tot-1<<" "<<1<<endl;
            return;
        }
        // for (int i = 1; i <= n; i++) {
        //     for (int j = 1; j <= m; j++) {
        //         cout<<tmp[i][j]<<" ";
        //     }
        //     cout<<endl;
        // }
        // cout<<endl;
    }
    cout<<tar-a[1][1]<<endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);
    int T = 1;
    cin>>T;
    while(T--) {
        solve();
    }
    return 0;
}