#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define fi first
#define se second

ll calc(char x){
	if(x == 'T') return 10ll;
	if(x == 'J') return 11ll;
	if(x == 'Q') return 12ll;
	if(x == 'K') return 13ll;
	if(x == 'A') return 14ll;
	return (ll)(x-'0');
}

string c1[13] = {"2","3","4","5","6","7","8","9","T","J","Q","K","A"};
string c2[4] = {"C","D","H","S"};

vector<string> a(6);
vector<string> b(6);
ll encode(int type, vector<int> ranks){
	ll ans = type;
	for(int x: ranks){
		ans = ans * 15 + x;
	}
	return ans;
}

ll calc(const vector<string> &x){
	vector<int> v;
	int cnt[15] = {};
	bool flush = true;
	for(int i = 1; i <= 5; i++){
		int r = calc(x[i][0]);
		v.push_back(r);
		cnt[r]++;
		if(x[i][1] != x[1][1]) flush = false;
	}
	sort(v.begin(), v.end(), greater<int>());

	vector<int> uni = v;
	uni.erase(unique(uni.begin(), uni.end()), uni.end());
	bool straight = false;
	vector<int> straightRank;
	if((int)uni.size() == 5){
		if(uni[0] - uni[4] == 4){
			straight = true;
			straightRank = uni;
		}else if(uni == vector<int>{14, 5, 4, 3, 2}){
			straight = true;
			straightRank = {5, 4, 3, 2, 1};
		}
	}

	if(straight && flush){
		if(straightRank == vector<int>{14, 13, 12, 11, 10})
			return encode(9, straightRank);
		return encode(8, straightRank);
	}

	int four = 0, three = 0;
	vector<int> pairs, single;
	for(int r = 14; r >= 2; r--){
		if(cnt[r] == 4) four = r;
		else if(cnt[r] == 3) three = r;
		else if(cnt[r] == 2) pairs.push_back(r);
		else if(cnt[r] == 1) single.push_back(r);
	}

	if(four){
		return encode(7, {four, four, four, four, single[0]});
	}
	if(three && !pairs.empty()){
		return encode(6, {three, three, three, pairs[0], pairs[0]});
	}
	if(flush){
		return encode(5, v);
	}
	if(straight){
		return encode(4, straightRank);
	}
	if(three){
		return encode(3, {three, three, three, single[0], single[1]});
	}
	if((int)pairs.size() == 2){
		return encode(2, {pairs[0], pairs[0], pairs[1], pairs[1], single[0]});
	}
	if((int)pairs.size() == 1){
		return encode(1, {pairs[0], pairs[0], single[0], single[1], single[2]});
	}
	return encode(0, v);
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	vector<string> deck;
	for(int i = 0; i < 13; i++){
		for(int j = 0; j < 4; j++){
			deck.push_back(c1[i]+c2[j]);
		}
	}
	int t;
	cin>>t;
	while(t--){
		set<string> st;
		for(int i = 1; i <= 4; i++){
			cin>>a[i];
			st.insert(a[i]);
		}
		for(int i = 1; i <= 4; i++){
			cin>>b[i];
			st.insert(b[i]);
		}
		vector<string> rest;
		for(string now: deck){
			if(!st.count(now)) rest.push_back(now);
		}
		vector<ll> scoreA(rest.size()), scoreB(rest.size());
		for(int i = 0; i < (int)rest.size(); i++){
			a[5] = rest[i];
			b[5] = rest[i];
			scoreA[i] = calc(a);
			scoreB[i] = calc(b);
		}

		bool ok = false;
		bool all = true;
		for(int i = 0; i < (int)rest.size(); i++){
			bool faguo = true;
			bool wo = false;
			for(int j = 0; j < (int)rest.size(); j++){
				if(i == j) continue;
				if(scoreA[j] > scoreB[i]){
					faguo = false;
					wo = true;
				}else if(scoreA[j] == scoreB[i]){
					faguo = false;
				}
			}
			if(!wo) all = false;
			if(faguo){
				ok = true;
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
