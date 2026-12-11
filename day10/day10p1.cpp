#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 1e18;
const ll UNREACH = 1e12;

vector<int> dx = {-1, 0, 1, 0};
vector<int> dy = {0, -1, 0, 1};

vector<vector<int>> bfs(const pair<int, int>& r, const vector<string>& g) {
    int n = g.size(), m = g[0].size();
    vector<vector<int>> vis(n, vector<int>(m, -1));
    queue<pair<int, int>> q;
    q.push(r);
    vis[r.first][r.second] = 0;
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i], ny = y + dy[i];
            if (nx < 0 || ny < 0 || nx >= n || ny >= m) continue;
            if (vis[nx][ny] != -1 || g[nx][ny] == '#') continue;
            vis[nx][ny] = vis[x][y] + 1;
            q.push({nx, ny});
        }
    }
    return vis;
}

pair<ll, vector<int>> hungarian(const vector<vector<ll>>& a) {
    int n = a.size(), m = a[0].size();
    vector<ll> u(n + 1, 0), v(m + 1, 0);
    vector<int> p(m + 1, 0), way(m + 1, 0);
    for (int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        vector<ll> minv(m + 1, INF);
        vector<char> used(m + 1, false);
        do {
            used[j0] = true;
            int i0 = p[j0], j1 = 0;
            ll delta = INF;
            for (int j = 1; j <= m; j++) {
                if (used[j]) continue;
                ll cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) minv[j] = cur, way[j] = j0;
                if (minv[j] < delta) delta = minv[j], j1 = j;
            }
            for (int j = 0; j <= m; j++) {
                if (used[j]) u[p[j]] += delta, v[j] -= delta;
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    vector<int> ans(n, -1);
    for (int j = 1; j <= m; j++)
        if (p[j]) ans[p[j] - 1] = j - 1;
    ll cost = 0;
    for (int i = 0; i < n; i++) cost += a[i][ans[i]];
    return {cost, ans};
}

void solve() {
    vector<string> g;
    string s;
    while (cin >> s) g.push_back(s);
    if (g.empty()) return;

    int n = g.size(), m = g[0].size();
    vector<pair<int, int>> r, sh;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '@') r.push_back({i, j});
            else if (g[i][j] == 'S') sh.push_back({i, j});
        }

    int R = r.size(), S = sh.size();
    if (R == 0 || S == 0) { cout << 0 << '\n'; return; }

    vector<vector<ll>> dist(R, vector<ll>(S));
    for (int i = 0; i < R; i++) {
        auto d = bfs(r[i], g);
        for (int j = 0; j < S; j++) {
            int x = d[sh[j].first][sh[j].second];
            dist[i][j] = (x == -1 ? UNREACH : x);
        }
    }

    ll cost;
    if (R <= S) {
        cost = hungarian(dist).first;
    } else {
        vector<vector<ll>> t(S, vector<ll>(R));
        for (int i = 0; i < R; i++)
            for (int j = 0; j < S; j++) t[j][i] = dist[i][j];
        cost = hungarian(t).first;
    }

    if (cost >= UNREACH) cout << "IMPOSSIBLE\n";
    else cout << cost << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
