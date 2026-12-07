#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
	string s;
	map<string, pair<ll, ll>> pos;
	vector<tuple<string, string, ll, ll>> rel;
	vector<tuple<string, string, string>> mid;
	while(getline(cin, s)){
		if(!s.empty() && s.back() == '\r') s.pop_back();
		if(s.empty()) continue;
		if(s.find("between") != string::npos){
			istringstream iss(s);
			string z, a, b, x, c, y;
			iss >> z >> a >> b >> x >> c >> y;
			mid.push_back({z, x, y});
		}
		else if(s.find("from") != string::npos){
			string st = s.substr(0, s.find(' '));
			string en = s.substr(s.rfind(' ') + 1);
			int p = s.find(' ', s.find(' ') + 1);
			int c = s.find(',');
			int e = s.find(' ', c);
			ll d1 = stoll(s.substr(p + 1, c - p - 1));
			ll d2 = stoll(s.substr(c + 1, e - c - 1));
			rel.push_back({st, en, d1, d2});
		}
		else{
			int p1 = s.rfind(' '), p2 = s.find(',');
			ll x = stoll(s.substr(p1 + 1, p2 - p1 - 1)), y = stoll(s.substr(p2 + 1));
			string place = s.substr(0, s.find(' '));
			pos[place] = {x, y};
		}
	}
	bool changed = true;
	while(changed && !pos.count("SHOVEL")){
		changed = false;
		for(auto& [y, x, d1, d2] : rel){
			if(pos.count(x) && !pos.count(y)){
				pos[y] = {pos[x].first + d1, pos[x].second + d2};
				changed = true;
			}
		}
		for(auto& [z, x, y] : mid){
			if(pos.count(x) && pos.count(y) && !pos.count(z)){
				pos[z] = {(pos[x].first + pos[y].first) / 2, (pos[x].second + pos[y].second) / 2};
				changed = true;
			}
		}
	}
	if(pos.count("SHOVEL")) cout << pos["SHOVEL"].first << ',' << pos["SHOVEL"].second << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    while (t--) solve();
    return 0;
}
