#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int b1 (int n){
    string inp = to_string(n);
    for(char& c : inp) if(c == '0') c = '9';
    return stoi(inp);
}

int b2 (int n){
    string inp = to_string(n);
    inp += '5';
    return stoi(inp);
}

int b3 (int n) {
    string inp = to_string(n);
    for(char&c : inp) if(c == '1') c = '9';
    return stoi(inp);
}

int b4 (int n){
    if (n <= 0) return 0;
    string s; 
    while(n > 0){
        s += char(n%8 + '0');
        n /= 8;
    }
    reverse(s.begin(), s.end());
    return stoi(s);
}

int b5 (int n) {return 7*n;}

int b6 (int n) {return n/10;}

int b7 (int n) {return stoi(to_string(n) + '7');}

int b8 (int n) {return 9*n;}

int b9 (int n) {return n/3;}

set<string> seen;
int (*ops[])(int) = {b1, b2, b3, b4, b5, b6, b7, b8, b9};

void f(int n){
    string nn = to_string(n);
    if((int)nn.size() > 4 || seen.count(nn)) return;

    seen.insert(nn);
    for(int i = 0; i < 9; i++) f(ops[i](n));
}

void solve() {
    f(0);
    ll ans = 0; 
    for(auto& i : seen) ans += 1ll*stoi(i);
    cout << ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    //cin >> t;
    while (t--) solve();
    return 0;
}
