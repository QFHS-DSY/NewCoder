#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define MOD 1e9-7
#define fi first
#define se second

const int N=2e5+10;
bool vis[70];

ll calc(char x){
	if(x == 'T') return 10ll;
	if(x == 'J') return 11ll;
	if(x == 'Q') return 12ll;
	if(x == 'K') return 13ll;
	if(x == 'A') return 14ll;
	return (ll)(x-'0');
}

ll calc(string &s)
{
	ll ans = 0;
	if (s[1] == 'C') ans = 0;
	else if (s[1] == 'D') ans = 15;
	else if (s[1] == 'S') ans = 30;
	else if (s[1] == 'H') ans = 45;
	ans += calc(s[0]);
	return ans;
}

bool cmp(string &a, string &b){
	return calc(a[0]) < calc(b[0]);
}
ll mi[10];
string c1[13] = {"2","3","4","5","6","7","8","9","T","J","Q","K","A"};
string c2[4] = {"C","D","H","S"};

vector<string> a(6);
vector<string> b(6);
ll calc(vector<string> &x){
	sort(x.begin()+1,x.begin()+6,cmp);
	vector<pair<string,int>> now;
	now.push_back({"++",1});
	for(int i = 1; i <= 5; i++){
		if(now.empty() || now.back().fi[0] != x[i][0]){
			now.push_back(make_pair(x[i],1));
		}else{
			now.back().se++;
		}
	}
	// cout<<now.size()<<endl;
	// if (now.size() == 2)
	// {
	// 	for (int i = 1; i <= 5; i++)
	// 	{
	// 		cout<<x[i]<<" ";
	// 	}
	// }
	if (now.size() == 6)
	{
		bool shunzi = true;
		bool tonghua = true;
		for (int i = 2; i <= 5; i++)
		{
			if (calc(now[i].fi[0]) != calc(now[i-1].fi[0])+1)
			{
				shunzi = false;
			}
			if (now[i].fi[1] != now[i-1].fi[1])
			{
				tonghua = false;
			}
		}
		if (now[1].fi[0] == '2' && now[2].fi[0] == '3' && now[3].fi[0] == '4' &&now[4].fi[0] == '5' && now[5].fi[0] == 'A')
		{
			ll ans = mi[5]*5+mi[4]*4+mi[3]*3+mi[2]*2+mi[1]*1;
			if (tonghua) ans += mi[6]*8;
			else ans += mi[6]*4;
			//cout<<ans<<endl;
			return ans;
		}
		if (!shunzi && !tonghua)
		{
			ll ans = 0;
			for (int i = 5; i >= 1; i--)
			{
				ans += calc(now[i].fi[0])*mi[i];
			}
			return ans;
		}else if (!shunzi && tonghua){
			ll ans = 0;
			for (int i = 5; i >= 1; i--)
			{
				ans += calc(now[i].fi[0])*mi[i];
			}
			return ans+mi[6]*5;
		}else if (shunzi && !tonghua)
		{
			ll ans = 0;
			for (int i = 5; i >= 1; i--)
			{
				ans += calc(now[i].fi[0])*mi[i];
			}
			return ans+mi[6]*4;
		}else
		{
			ll ans = 0;
			for (int i = 5; i >= 1; i--)
			{
				ans += calc(now[i].fi[0])*mi[i];
			}
			return ans+mi[6]*8;
		}
	}
	if (now.size() == 5)
	{
		ll t = 3;
		ll ans = 0;
		for (int i = 4; i >= 1; i--)
		{
			if (now[i].se == 2)
			{
				ans += calc(now[i].fi[0])*(mi[5]+mi[4]);
			}else
			{
				ans += calc(now[i].fi[0])*(mi[t--]);
			}
		}
		return ans+mi[6];
	}
	if (now.size() == 4)
	{
		int maxx = 0;
		// cout<<maxx<<endl;
		for (int i = 3; i >= 1; i--)
		{
			maxx = max(maxx,now[i].se);
		}
		// cout<<maxx<<endl;
		if (maxx == 2)
		{
			ll ans = 0;
			ll t1 = 5;
			ll t2 = 1;
			for (int i = 3; i >= 1; i--)
			{
				if (now[i].se == 2)
				{
					ans += calc(now[i].fi[0])*(mi[t1]+mi[t1-1]);
					t1 -= 2;
				}else
				{
					ans += calc(now[i].fi[0])*(mi[t2--]);
				}
			}
			return ans+mi[6]*2;
		}else
		{
			ll ans = 0;
			ll t1 = 5;
			ll t2 = 2;
			for (int i = 3; i >= 1; i--)
			{
				if (now[i].se == 3)
				{
					ans += calc(now[i].fi[0])*(mi[t1]+mi[t1-1]+mi[t1-2]);
					t1 -= 3;
				}else
				{
					ans += calc(now[i].fi[0])*(mi[t2--]);
				}
			}
			return ans+mi[6]*3;
		}
	}
	int maxx = 0;
	for (int i = 1; i <= 2; i++)
	{
		maxx = max(maxx,now[i].se);
	}
	if (maxx == 4)
	{
		ll ans = 0;
		int t1 = 5;
		int t2 = 1;
		for (int i = 2; i >= 1; i--)
		{
			if (now[i].se == 4)
			{
				ans += calc(now[i].fi[0])*(mi[t1]+mi[t1-1]+mi[t1-2]+mi[t1-3]);
				t1 -= 4;
			}else
			{
				ans += calc(now[i].fi[0])*(mi[t2--]);
			}
		}
		return ans+mi[6]*7;
	}else
	{
		ll ans = 0;
		int t1 = 5;
		int t2 = 2;
		for (int i = 2; i >= 1; i--)
		{
			if (now[i].se == 3)
			{
				ans += calc(now[i].fi[0])*(mi[t1]+mi[t1-1]+mi[t1-2]);
				t1 -= 3;
			}else
			{
				ans += calc(now[i].fi[0])*(mi[t2]+mi[t2-1]);
				t2--;
			}
		}
		return ans+mi[6]*6;
	}
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t;
	cin>>t;
	mi[0] = 1;
	for (int i = 1; i <= 9; i++)
	{
		mi[i] = mi[i-1]*15;
	}
	while(t--){
		for (int i = 0; i < 70; i++)
		{
			vis[i] = false;
		}
		for(int i = 1; i <= 4; i++){
			cin>>a[i];
			vis[calc(a[i])] = true;
		}
		for(int i = 1; i <= 4; i++){
			cin>>b[i];
			vis[calc(b[i])] =true;
		}
		vector<string> oa = a;
		vector<string> ob = b;
		//cout<<"OK"<<endl;
		bool ok = false;
		bool all = true;
		for(int i = 0; i < 13; i++){
			for(int j = 0; j < 4; j++){
				string now = c1[i]+c2[j];
				if(vis[calc(now)]) continue;
				vis[calc(now)] = true;
				bool faguo = true;
				bool wo = false;
				string tmp;
				for(int ti = 0; ti <13; ti++){
					for(int tj = 0; tj < 4; tj++){
						tmp = c1[ti]+c2[tj];
						if(vis[calc(tmp)]) continue;
						b[5] = now;
						a[5] = tmp;
						// cout<<now<<" "<<tmp<<endl;
						ll x = calc(a);
						ll y = calc(b);
						//if (tmp == "AC") cout<<x<<" "<<y<<endl;
						if (x > y)
						{
							//if (now == "4S" || now == "4H")cout<<now<<" "<<tmp<<endl;
							faguo = false;
							wo = true;
						}else if (y > x)
						{

						}else
						{
							faguo = false;
						}
						// if (now == "AS")
						// {
						// 	cout<<now<<" "<<tmp<<endl;
						// 	cout<<y<<" "<<x<<endl;
						// }
						a = oa;
						b = ob;
					}
				}
				vis[calc(now)] = false;
				if (!wo) all = false;
				if (faguo)
				{
					//cout<<now<<endl;
					ok = true;
				}
			}
		}
		if (ok)
		{
			cout<<"GeiWoCaPiXie"<<endl;
		}else if (all)
		{
			cout<<"WoYaoYanPai"<<endl;
		}else
		{
			cout<<"PaiMeiYouWenTi"<<endl;
		}
	}
	return 0;
}