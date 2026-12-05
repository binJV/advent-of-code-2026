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
	vector<int> cnt(6, 0);                          // new: count each color
	for(char& c : s) cnt[mp[c]]++;
	long long ans = 0;
	int cur = 0;                                    // changed: index instead of char ('r' = 0)
	for(int step = 0; step < (int)s.size(); step++){
		int best = -1;                              // new: pick the farthest available color
		for(int j = 0; j < 6; j++)
			if(cnt[j] > 0 && (best == -1 || m[cur][j] > m[cur][best])) best = j;
		ans += 1ll*m[cur][best];
		cnt[best]--;
		cur = best;
	}
	cout << ans;
	return 0;

}
