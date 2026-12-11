#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
const int INF = 1e9;

ll solve(vector<string>& g) {
    int h = g.size();
    auto open = [&](int i, int j) { return i >= 0 && i < h && j >= 0 && j < (int)g[i].size() && g[i][j] != '#'; };
    vector<vector<int>> id(h);
    for (int i = 0; i < h; i++) id[i].assign(g[i].size(), -1);

    vector<vector<array<int, 4>>> nx;
    vector<vector<bool>> sh;
    vector<int> sz;
    for (int i = 0; i < h; i++)
        for (int j = 0; j < (int)g[i].size(); j++) {
            if (g[i][j] != '@') continue;
            assert(id[i][j] == -1);
            vector<pair<int, int>> cl{{i, j}};
            id[i][j] = 0;
            for (int x = 0; x < (int)cl.size(); x++) {
                auto [a, b] = cl[x];
                for (int d = 0; d < 4; d++) {
                    int u = a + dr[d], v = b + dc[d];
                    if (open(u, v) && id[u][v] == -1) id[u][v] = cl.size(), cl.push_back({u, v});
                }
            }
            int n = cl.size();
            vector<array<int, 4>> t(n);
            vector<bool> s(n);
            for (int x = 0; x < n; x++) {
                auto [a, b] = cl[x];
                for (int d = 0; d < 4; d++) {
                    int u = a + dr[d], v = b + dc[d];
                    t[x][d] = open(u, v) ? id[u][v] : x;
                }
                s[x] = g[a][b] == 'S';
            }
            nx.push_back(t), sh.push_back(s), sz.push_back(n);
        }
    int k = nx.size(), tot = 0;
    vector<int> B(k), off(k);
    for (int r = 0; r < k; r++) {
        while ((1 << B[r]) < sz[r]) B[r]++;
        off[r] = tot, tot += B[r];
    }
    assert(tot <= 64);

    vector<vector<int>> one(k);
    for (int r = 0; r < k; r++) {
        int n = sz[r];
        vector<vector<int>> rev(n);
        for (int x = 0; x < n; x++)
            for (int d = 0; d < 4; d++) rev[nx[r][x][d]].push_back(x);
        auto& D = one[r];
        D.assign(n, INF);
        queue<int> q;
        for (int x = 0; x < n; x++) if (sh[r][x]) D[x] = 0, q.push(x);
        while (!q.empty()) {
            int x = q.front(); q.pop();
            for (int y : rev[x]) if (D[y] == INF) D[y] = D[x] + 1, q.push(y);
        }
    }

    vector<pair<int, int>> prs;
    vector<vector<int>> pd;
    for (int a = 0; a < k; a++)
        for (int b = a + 1; b < k; b++) {
            int na = sz[a], nb = sz[b], N = na * nb;
            vector<int> head(N, -1), nxt(4 * N), to(4 * N);
            int ec = 0;
            for (int x = 0; x < na; x++)
                for (int y = 0; y < nb; y++)
                    for (int d = 0; d < 4; d++) {
                        int t = nx[a][x][d] * nb + nx[b][y][d];
                        to[ec] = x * nb + y, nxt[ec] = head[t], head[t] = ec++;
                    }
            vector<int> D(N, INF);
            vector<int> q;
            q.reserve(N);
            for (int x = 0; x < na; x++)
                for (int y = 0; y < nb; y++)
                    if (sh[a][x] && sh[b][y]) D[x * nb + y] = 0, q.push_back(x * nb + y);
            for (int qi = 0; qi < (int)q.size(); qi++) {
                int u = q[qi];
                for (int e = head[u]; e != -1; e = nxt[e])
                    if (D[to[e]] == INF) D[to[e]] = D[u] + 1, q.push_back(to[e]);
            }
            prs.push_back({a, b}), pd.push_back(move(D));
        }

    vector<int> p(k);
    auto dec = [&](ull s) {
        for (int r = 0; r < k; r++) p[r] = (s >> off[r]) & ((1ULL << B[r]) - 1);
    };
    auto heur = [&]() {
        int m = 0;
        for (int r = 0; r < k; r++) m = max(m, one[r][p[r]]);
        for (int i = 0; i < (int)prs.size(); i++) {
            auto [a, b] = prs[i];
            m = max(m, pd[i][p[a] * sz[b] + p[b]]);
        }
        return m;
    };

    ull s0 = 0;
    dec(s0);
    int h0 = heur();
    if (h0 >= INF) return -1;
    unordered_map<ull, int> gs;
    gs.reserve(1 << 20);
    gs[s0] = 0;
    vector<vector<pair<ull, int>>> bk(h0 + 1);
    bk[h0].push_back({s0, 0});
    for (int f = h0; f < (int)bk.size(); f++) {
        while (!bk[f].empty()) {
            auto [s, gv] = bk[f].back();
            bk[f].pop_back();
            if (gs[s] != gv) continue;
            dec(s);
            if (heur() == 0) return gv;
            for (int dir = 0; dir < 4; dir++) {
                ull t = 0;
                for (int r = 0; r < k; r++) t |= (ull)nx[r][p[r]][dir] << off[r];
                auto it = gs.find(t);
                if (it != gs.end() && it->second <= gv + 1) continue;
                vector<int> sv = p;
                dec(t);
                int hv = heur();
                p = sv;
                if (hv >= INF) continue;
                gs[t] = gv + 1;
                int nf = gv + 1 + hv;
                if (nf >= (int)bk.size()) bk.resize(nf + 1);
                bk[nf].push_back({t, gv + 1});
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<vector<string>> rg(1);
    string s;
    while (getline(cin, s)) {
        if (!s.empty() && s.back() == '\r') s.pop_back();
        if (s.empty()) { if (!rg.back().empty()) rg.push_back({}); }
        else rg.back().push_back(s);
    }
    if (rg.back().empty()) rg.pop_back();
    __int128 ans = 1;
    for (auto& g : rg) ans *= solve(g);
    string out;
    if (ans == 0) out = "0";
    while (ans > 0) out += char('0' + (int)(ans % 10)), ans /= 10;
    reverse(out.begin(), out.end());
    cout << out << "\n";
}
