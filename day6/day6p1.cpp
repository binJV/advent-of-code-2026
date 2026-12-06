#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    ifstream file("input.txt");
	map<int, vector<int>> mp;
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

	set<int> vis;
	queue<int> q;
	for(auto& e : mp){
		if(e.second.size() < 4) {
			vis.insert(e.first);
			q.push(e.first);
		}
	}
	vector<int> last;
	while(q.size()){
		int N = q.size();
		last.clear();
		while(N--){
			int u = q.front();
			q.pop();
			last.push_back(u);
			for(auto& v : mp[u]) {
				if(!vis.count(v)){
					q.push(v);
					vis.insert(v);
					//last.push_back();
				} 
			}
		}
	}

	for(int& k : last) cout << k << ' ';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
   // cin >> t;
    while (t--) solve();
    return 0;
}
