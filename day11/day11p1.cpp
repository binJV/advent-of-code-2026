#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
	ll acc = 416;
	string line;
	while(getline(cin, line)){
		stringstream ss(line);
		vector<string> inp;
		string word;
		while(ss >> word) inp.push_back(word);
		int n = inp.size();
		if(inp[2] == "acc"){
			ll val = stoll(inp[4]);
			if(inp.size() > 5) {
				string condition = inp[n-2];
				ll c = stoll(inp[n-1]);
				if(condition == ">" && acc > c) acc += val;
				else if(condition == "<" && acc < c) acc += val;
				else continue;
			}
			else{
				acc += val;
			}
		}
		else{
			ll val = stoll(inp[2]);
			if(inp.size() > 5) {
				string condition = inp[n-2];
				ll c = stoll(inp[n-1]);
				if(condition == ">" && acc > c) acc =  val - acc;
				else if(condition == "<" && acc < c) acc = val - acc;
				else continue;
			}
			else{
				acc = val - acc;
			}
		}
	}
	cout << acc;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    //cin >> t;
    while (t--) solve();
    return 0;
}
