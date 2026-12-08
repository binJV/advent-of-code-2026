#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
   string s; cin >> s;
   int pos, l; cin >> pos >> l;
   int n = 0;
   while(s.size() < pos + l){
	   string ss = s.substr(n, n+1);
	   reverse(ss.begin(), ss.end());
	   s += ss;
	   n++;
   }
   cout << s.substr(pos-1, l);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
