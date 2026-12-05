#include<bits/stdc++.h>
using namespace std;

int main(){
	ifstream file("input.txt");
	vector<string> v;
	string s; while(file >> s) v.push_back(s);
	int n = v.size();
	int ans = 0;
	for(int i = 0; i < n; i++){
		for(int j = 0; j < n; j++){
			if(v[i][j] != '#') continue;
			for(int a = 1; i + a < n && j + a < n; a++){
				for(int b = 0; b <= i && j + a + b < n; b++){
					if(v[i + a][j + b] == '#' &&          // p1
                      			 v[i + a - b][j + a + b] == '#' &&  // p2
                      			 v[i - b][j + a] == '#') ans++;
				}
			}
		}
	}
	cout << ans;
	return 0;
}

