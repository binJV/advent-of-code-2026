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
	map<string, int> id;
	for(auto& [k, v] : pos) id.insert({k, id.size()});
	for(auto& [y, x, d1, d2] : rel){ id.insert({y, id.size()}); id.insert({x, id.size()}); }
	for(auto& [z, x, y] : mid){ id.insert({z, id.size()}); id.insert({x, id.size()}); id.insert({y, id.size()}); }
	int n = id.size();
	vector<vector<double>> a;
	for(auto& [k, v] : pos){
		vector<double> row(n + 2, 0);
		row[id[k]] = 1; row[n] = v.first; row[n + 1] = v.second;
		a.push_back(row);
	}
	for(auto& [y, x, d1, d2] : rel){
		vector<double> row(n + 2, 0);
		row[id[y]] += 1; row[id[x]] -= 1; row[n] = d1; row[n + 1] = d2;
		a.push_back(row);
	}
	for(auto& [z, x, y] : mid){
		vector<double> row(n + 2, 0);
		row[id[z]] += 2; row[id[x]] -= 1; row[id[y]] -= 1;
		a.push_back(row);
	}
	int m = a.size(), r = 0;
	vector<int> where(n, -1);
	for(int col = 0; col < n && r < m; col++){
		int best = r;
		for(int i = r; i < m; i++) if(fabs(a[i][col]) > fabs(a[best][col])) best = i;
		if(fabs(a[best][col]) < 1e-9) continue;
		swap(a[r], a[best]);
		for(int j = n + 1; j >= col; j--) a[r][j] /= a[r][col];
		for(int i = 0; i < m; i++){
			if(i == r || fabs(a[i][col]) < 1e-9) continue;
			double f = a[i][col];
			for(int j = col; j < n + 2; j++) a[i][j] -= f * a[r][j];
		}
		where[col] = r++;
	}
	string target = "X";
	if(!id.count(target)){ cout << "not in input\n"; return; }
	int k = id[target], row = where[k];
	bool ok = row != -1;
	for(int j = 0; ok && j < n; j++) if(j != k && fabs(a[row][j]) > 1e-9) ok = false;
	if(ok) cout << llround(a[row][n]) << ',' << llround(a[row][n + 1]) << '\n';
	else cout << "undetermined\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    while (t--) solve();
    return 0;
}
