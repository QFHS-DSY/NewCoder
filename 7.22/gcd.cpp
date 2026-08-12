#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr int MAXN=10000;
int f[MAXN+1];
void solve() {
    f[1]=0;
    for (int i=2;i<MAXN;++i) {
        if (!f[i]) {
            for (int j=i*i;j<MAXN;j+=i) {
                f[j]=1;
            }
        }
    }


    for (int i=1;i<MAXN;++i) {
        if (!f[i]) cout<<i<<" ";
    }
}

int main() {
    freopen("t.txt","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
