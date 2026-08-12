#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long
//using ll=long long;
#define ull unsigned long long
#define ld long double
#define fi first
#define se second
#define INF 1e18
#define MOD 998244353
#define eps 1e-9
const int N=1e5+10;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll t;
    cin>>t;
    ll n,a,b;
//    bool can=true;
//    for(int n=9;n<10;n++)
//        for(int a=0;a<(1<<n)-1;a++)
//            for(int b=a+1;b<(1<<n);b++){
//                cout<<"n"<<n<<" a"<<a<<" b"<<b<<endl;
    while(t--){
        cin>>n>>a>>b;    
        ll cnt1=0;
        ll ta=a,tb=b;
        if(a>b)swap(a,b);
        vector<ll>b2(n,0);
        vector<ll>a2(n,0);
        while(ta){
            if(ta&1){
                cnt1++;
            }
            ta>>=1;
        }
        while(tb){
            if(tb&1){
                cnt1++;
            }
            tb>>=1;
        }
        if(cnt1%2==1){
            cout<<"No"<<endl;
            continue;
        }
        cout<<"Yes"<<endl;
        //
        vector<char>vis(1<<n,0);
        vis[a]=1;
        vis[b]=1;
        ll cur;
        ll tar;
        cur=b+3-2*(b%4);
        tar=a+3-2*(a%4);
        //
        ta=tar;
        ll msk=0;
        while(ta){
            if(ta&1){
                a2[msk]=1;
            }
            msk++;
            ta>>=1;
        }
        tb=cur;
        msk=0;
        while(tb){
            if(tb&1){
                b2[msk]=1;
            }
            msk++;
            tb>>=1;
        }
//        b2=cur
//        a2=tar
//        cout<<cur<<"c "<<tar<<"t "<<endl;
        ll dif=0;
        while(cur!=a){
            dif=0;
            //
            ll last=-1;
            for(int i=0;i<=n-1;i++){
                if(b2[i]==1&&a2[i]==0){
                    last=i;
                    dif++;
                    b2[i]=0;
                }
                else if(b2[i]==0&&a2[i]==1){
                    last=i;
                    dif++;
                    b2[i]=1;
                }
                if(dif==2)break;
            }
            //
            ll tmp=0;
            for(int i=0;i<n;i++){
                if(b2[i]==1){
                    tmp+=(1<<i);
                }
            }
            while(tmp==a||vis[tmp]||tmp==b){
                if(b2[last]==1)b2[last]=0;
                else b2[last]=1;
                dif--;
                for(int i=last+1;i<=n-1;i++){
                    if(b2[i]==1&&a2[i]==0){
                        dif++;
                        b2[i]=0;
                        last=i;
                    }
                    else if(b2[i]==0&&a2[i]==1){
                        dif++;
                        b2[i]=1;
                        last=i;
                    }
                    if(dif==2)break;
                }
                tmp=0;
                for(int i=0;i<n;i++){
                    if(b2[i]==1){
                        tmp+=(1<<i);
                    }
                }
            }
            cout<<min(tmp,cur)<<" "<<max(tmp,cur)<<endl;
//            if(tmp==a||tmp==b||cur==a||cur==b||vis[tmp]||vis[cur]){
//                cout<<"!!!!!!!!!!!!!!!!!!!"<<endl;
//            }
            vis[cur]=1;
            vis[tmp]=1;
            if(tmp==tar)break;
            ll nxt=tmp+3-2*(tmp%4);
            cur=nxt;
            tmp=cur;
            for(int i=0;i<=n-1;i++){
                b2[i]=tmp&1;
                tmp>>=1;
            }
        }
        for(int i=0;i<(1<<n);i++){
            if(vis[i]==1)continue;
            ll ans1=i,ans2=i+3-2*(i%4);
            cout<<min(ans1,ans2)<<" "<<max(ans1,ans2)<<endl;
            vis[ans1]=1;
            vis[ans2]=1;

        }

    }

    return 0;
}
