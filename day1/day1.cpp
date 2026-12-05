#include<bits/stdc++.h>
using namespace std;

int main(){
	long long ans1 = 1, ans2 = 1;
	ifstream file("input.txt");
	unordered_map<long long, long long> mp;
	long long x;
	while(file >> x){
		mp[x]++;
	}
	
	vector<pair<long long, long long>> v(mp.begin(), mp.end());
	long long k = min<long long>(3, v.size());
	partial_sort(v.begin(), v.begin() + k, v.end(), [](auto& a, auto& b) {return a.second < b.second; });

	for(int i = 0; i < k; i++) {
		ans1 *= v[i].second;
		ans2 *= v[i].first;
	}
	cout << ans1 << " " << ans2;
	return 0;
}
