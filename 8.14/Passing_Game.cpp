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
    cin.tie(nullptr), cout.tie(nullptr);
    //cout<<fixed<<setprecision(15);

    int n,mi=INT_MAX;cin>>n;
    vector<int> a(n),b;
    for (int i=0;i<n;++i) cin>>a[i],mi=min(mi,a[i]);
    
    ll ans=mi*n;
    for (int i=0;i<n;++i) {
        a[i]-=mi;
        if (a[i]==0) b.emplace_back(i);
    } 

    ll tmp=0,mx=0,l=b.back(),r=b.front();
    if ((r+n-l-1)%n==1) tmp=1;
    for (int i=l+1;i%n<r-1;++i) {
        cout<<i<<endl;
        if (a[i%n]<=a[(i+1)%n]) tmp+=2*a[i%n],a[i%n]=0,a[(i+1)%n]-=a[i%n];
        else tmp+=2*a[(i+1)%n],a[i%n]-=a[(i+1)%n],a[(i+1)%n]=0;
        if (i==(r-2+n)%n && a[i%n]>0) {cout<<i<<endl;tmp++; }
    }
    mx=max(mx,tmp),tmp=0;
    for (int i=0;i<b.size()-1;++i) {
        l=b[i],r=b[i+1],tmp=0;
        if ((r-l-1)==1) tmp=1;
        for (int i=l+2;i<r;++i) {
            if (a[i-1]<=a[i]) tmp+=2*a[i-1],a[i-1]=0,a[i]-=a[i-1];
            else tmp+=2*a[i],a[i-1]-=a[i],a[i]=0;
            if (i==r-1 && a[i-1]>0) tmp++; 
        }
        mx=max(mx,tmp);
    }

    cout<<ans+mx<<endl;
    return 0;
}
