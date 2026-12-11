#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using P = pair<ll, ll>;

const ll INF = 2e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<vector<string>> prog;
    string line;
    while (getline(cin, line)) {
        stringstream ss(line);
        vector<string> t;
        string w;
        while (ss >> w) t.push_back(w);
        if (!t.empty()) prog.push_back(t);
    }
    vector<P> cur = {{2026, 2026}};
    for (int i = (int)prog.size() - 1; i >= 0; i--) {
        auto& t = prog[i];
        bool add = t[2] == "acc";
        ll x = add ? stoll(t[4]) : stoll(t[2]);
        auto inv = [&](P p) -> P {
            if (add) return {p.first - x, p.second - x};
            return {x - p.second, x - p.first};
        };
        vector<P> nxt;
        auto push = [&](P p, P c) {
            ll l = max(p.first, c.first), r = min(p.second, c.second);
            if (l <= r) nxt.push_back({l, r});
        };
        if (t.size() > 5) {
            ll y = stoll(t.back());
            P yes, no;
            if (t[t.size() - 2] == "<") yes = {-INF, y - 1}, no = {y, INF};
            else yes = {y + 1, INF}, no = {-INF, y};
            for (auto p : cur) push(p, no), push(inv(p), yes);
        } else {
            for (auto p : cur) nxt.push_back(inv(p));
        }
        sort(nxt.begin(), nxt.end());
        cur.clear();
        for (auto [l, r] : nxt) {
            if (!cur.empty() && l <= cur.back().second + 1) cur.back().second = max(cur.back().second, r);
            else cur.push_back({l, r});
        }
    }
    ll ans = 0;
    for (auto [l, r] : cur) ans += r - l + 1;
    cout << ans << "\n";
}
