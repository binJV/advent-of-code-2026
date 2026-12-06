#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using cd = complex<long double>;

map<int, vector<int>> mp;

map<int, int> bfs(int s) {
	map<int, int> d;
	d[s] = 0;
	queue<int> q;
	q.push(s);
	while(q.size()){
		int u = q.front();
		q.pop();
		for(auto& v : mp[u]) {
			if(!d.count(v)){
				d[v] = d[u] + 1;
				q.push(v);
			}
		}
	}
	return d;
}

void solve() {
    ifstream file("input.txt");
	string s;
	while (getline(file, s)){
		if(s.empty()) continue;
		for(char& c : s) if(c == '-' || c == ',') c = ' ';
		stringstream ss(s);
		int u, v;
		ss >> u;
		while (ss >> v){
			mp[u].push_back(v);
			mp[v].push_back(u);
		}
	}

	vector<int> corners;
	for(auto& e : mp) if(e.second.size() == 2) corners.push_back(e.first);
	int A = corners[0];
	auto dA = bfs(A);
	int B = -1;
	for(int& c : corners) if(c != A && (B == -1 || dA[c] < dA[B])) B = c;
	int W = dA[B];
	auto dB = bfs(B);

	map<int, cd> pos;
	for(auto& e : mp){
		int u = e.first;
		ll x = (dA[u] - dB[u] + W) / 2;
		ll y = (dA[u] + dB[u] - W) / 2;
		pos[u] = cd(x, y);
	}

	cd q1(47, 30), q2(29, 59), q3(56, 35);
	for(int flip = 0; flip < 2; flip++){
		auto f = [&](cd z) { return flip ? conj(z) : z; };
		cd a = (q2 - q1) / (f(pos[2]) - f(pos[1]));
		cd b = q1 - a * f(pos[1]);
		if(abs(a * f(pos[3]) + b - q3) < 1e-6){
			cd r = a * f(pos[2026]) + b;
			cout << llround(r.real()) << ',' << llround(r.imag()) << '\n';
			return;
		}
	}
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
   // cin >> t;
    while (t--) solve();
    return 0;
}
