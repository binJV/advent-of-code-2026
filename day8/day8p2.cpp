#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll g(ll x, ll l0){
	ll s = 0, e = 1e9;
	ll k = -1;
	while(s <= e){
		ll mid = (s + e)/2;
		if(x <= (l0 + (mid*(mid+1))/2)){
			k = mid;
			e = mid - 1;
		}
		else s = mid + 1;
	}
	return k;
}

char f(ll x, string& s, ll l0, ll k){
	if(x <= l0 && x >= 1) return s[x];
	ll lk = l0 + (k*(k-1))/2;
	char a;
	ll m = g(2*k-x+lk, l0);
	//if(x <= lk) a = f(x, s, l0, m);
	a = f(2*k-x+lk, s, l0, m);
	return a;
}

void solve() {
    string s; cin >> s;
	s = '.' + s;
	string ans;
	ll l0 = s.size()-1;
	ll pos, l; cin >> pos >> l;
	pos += 100000000000000;
	for(ll x = pos; x < pos + l; x++){
		ll k = g(x, l0);
		ans += f(x, s, l0, k);
	}
	cout << ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    //cin >> t;
    while (t--) solve();
    return 0;
}
