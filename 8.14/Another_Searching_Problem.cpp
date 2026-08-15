#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long
#define ld long double
#define fi first
#define se second
#define INF 1e18
#define MOD 1000000007
#define eps 1e-9

const int N=2e3+10;

int main() {
//    ios::sync_with_stdio(0);
//    cin.tie(0);
    ll t;
    cin>>t;
    while(t--){
        ll k;
        cin>>k;
        ll ori=k;
        if(k%2==1){
            cout<<-1<<endl;
            continue;
        }
        vector<pair<ll,ll>>ans;
        ll tot=1;
        ll x=2;
        bool f=false;
        while(k){
            if(k<=(3+x)*x){
                ll nw=k/2;
                for(int i=1;i<=nw;i++){
                    ans.push_back({tot,tot+i});
                }
                k-=(3*x)*x;
                f=true;
                tot+=nw;
                break;
            }
            ll cur=0;
            vector<ll>node;
            while(cur<k){
                node.push_back(tot);
                ll nxt=(cur+3+x)*x;
                if(nxt>k)break;
                for(int i=1;i<=x;i++){
                    ans.push_back({tot,tot+i});
                    ans.push_back({tot+i,tot+x+1});
                }
                tot+=x+1;
                cur=nxt;
            }
//            cout<<tot<<endl;
//            cout<<cur<<" !!!!!!!!!!!!!  "<<k<<endl;
            k-=cur;
//            ll p=node.size();
//            p--;
//            for(ll nod:node){
//                cout<<nod<<" ";
//            }cout<<"!!!!!!"<<endl;

//            while(k){
//                ll curnode=node[p];
//                ll msk=2*(1<<p);
//                p--;
//                cout<<"k "<<k<<" msk "<<msk<<endl;
//                while(k>=msk){
//                    k-=msk;
//                    ans.push_back({curnode,tot+1});
//                    tot++;
//                }
//            }
            tot++;
//            cout<<"??"<<endl;
            break;
        }
        
        //
        //cout<<k<<endl;
        //cout<<ori-k<<endl;
        //
        if(!f){
            ll p=0;
            k/=2;
            while(k){
                if(k&1){
                    ans.push_back({p*3+1,tot});
                    tot++;
                }
                p++;
                k>>=1;
            }
        }
        cout<<tot<<" "<<ans.size()<<endl;
        for(auto[u,v]:ans){
            cout<<u<<" "<<v<<endl;
        }
        //cout<<endl;
    }
    return 0;
}
/*
1
100000
*/