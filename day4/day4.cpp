#include<bits/stdc++.h>
#define ll long long
using namespace std;
map<char, int> mp;

bool f(vector<string>& v){
	ll n = v[0].size();
	vector<ll> freq(6, 0);
	ll m = v.size();
	for(ll j = 0; j < n; j++){
		freq.assign(6, 0);
		for(ll i = 0; i < m; i++) if(v[i][j] != '?') freq[mp[v[i][j]]]++;
		ll uni = 0;
		for(auto& vv : freq) uni += (vv > 0);
		if(uni > 1) return false;
	}
	return true;
}

int solve(const string& s){
	ll n = s.size();
	vector<string> v;
	for(ll p = 1; p <= n; p++){
		v.clear();
		string temp = s;
		while((ll)temp.size() % p != 0) temp += '?';
		ll l = temp.size();
		for(ll j = 0; j < l; j += p) v.push_back(temp.substr(j, p));
		if(f(v)) return p;
	}
	return n; // not reached: p = n always works
}

int main(){
	ifstream file("input.txt");
	if(!file){ cout << "can't open input.txt\n"; return 1; }
	ll ans = 0;
	string inp;
	string s;
	string col = "roygbv";
	for(ll i = 0; i < col.size(); i++) mp[col[i]] = i;
	while(file >> s) inp += s;
	cout << solve(inp);	
	return 0;
}
