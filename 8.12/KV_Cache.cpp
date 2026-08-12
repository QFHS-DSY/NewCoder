#pragma optimize("O3")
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
const int N=1e6+10;
ll ans=0;
ll n,m;
ll nex[N][26],cnt;
ll par[N];
bool curin[N];
ll cursize=0;
ll chcnt[N];
vector<ll>nxt[N];
ll ptr[N];
void insert(string &str,ll l,ll idx) {
    ll p=0;
    for(int i=0;i<l;i++){
        ll c=str[i]-'a';
        if(!nex[p][c]){
            nex[p][c]=++cnt;
            par[nex[p][c]]=p;
        }
        ll id=nex[p][c];
        nxt[id].push_back(idx);
        p=id;
    }
}
priority_queue<pair<ll,ll>>pq;
void qry(string&str,ll l){
    ll p=0;
    for(int i=0;i<l;i++){
        ll c=str[i]-'a';
        ll idx=nex[p][c];
        ptr[idx]++;
        if(!curin[idx]){
            curin[idx]=1;
            cursize++;
            ans++;
            chcnt[p]++;
        }
        p=idx;
    }
    p=0;
    ll nxtime;
    for(int i=0;i<l;i++){
        ll c=str[i]-'a';
        ll idx=nex[p][c];
        if(chcnt[idx]==0&&curin[idx]){
        	if(ptr[idx]<nxt[idx].size())nxtime=nxt[idx][ptr[idx]];
        	else nxtime=INF;
            pq.push({nxtime,idx});
        }
        p=idx;
    }
    while(cursize>m&&!pq.empty()){
        auto[last,id]=pq.top();
		pq.pop();
        if(!curin[id])continue;
        if(chcnt[id]>0)continue;
        cursize--;
        curin[id]=0;
        ll parent=par[id];
        chcnt[parent]--;
//        cout<<"del "<<id<<" last "<<last<<" val "<<val[id]<<endl;
        if(chcnt[parent]==0&&curin[parent]){
        	if(ptr[parent]<nxt[parent].size())nxtime=nxt[parent][ptr[parent]];
        	else nxtime=INF;
            pq.push({nxtime,parent});
        }
    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    cin>>n>>m;
    vector<string>s(n+1);
    for(int i=1;i<=n;i++)cin>>s[i];
    for(int i=1;i<=n;i++){
        string str=s[i];
        ll len=str.size();
        insert(str,len,i);
    }
    for(int i=1;i<=n;i++){
        string str=s[i];
        qry(str,str.size());
//        cout<<ans<<endl;
    }
    cout<<ans<<endl;
    return 0;
}
/*
4 1
abd
abc
acd
acb
9
4 2
abd
acd
abc
acb
8
4 2
aa ab
ba aa
*/