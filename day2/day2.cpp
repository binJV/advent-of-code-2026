#include<bits/stdc++.h>
using namespace std;

int main(){
	vector<vector<int>> m(6, vector<int>(6));
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			m[i][j] = (j-i+6) % 6;
			if(m[i][j] == 0) m[i][j] = 6;
		}
	}
	ifstream file("input.txt");
	string s; file >> s;
	string p = "roygbv";
	map<char, int> mp;
	for(int i = 0; i < 6; i++) mp[p[i]] = i;
	long long ans = 0;
	char cur = 'r';
	for(char& c : s){
		ans += 1ll*m[mp[cur]][mp[c]];
		cur = c;
	}
	cout << ans;
	return 0;

}
