#include <bits/stdc++.h>
using namespace std;
using ll = long long;


const int dr[4] = {-1, 0, 1, 0};
const int dc[4] = {0, 1, 0, -1};
const string SHAPES = "|-F7LJ";
const int COST[6] = {2, 3, 5, 7, 11, 13};
const int CONN[6][4] = {
    {1, 0, 1, 0},  
    {0, 1, 0, 1}, 
    {0, 1, 1, 0},  
    {0, 0, 1, 1},  
    {1, 1, 0, 0}, 
    {1, 0, 0, 1}, 
};

int H, W, cells;            
vector<string> g;
vector<array<int, 4>> e;     
vector<int> deg;            
vector<int> oth, plen;       
bool closed = false;          

struct Change { int kind, id, a, b; };   
vector<Change> trail;
vector<int> q;                

int nb(int id, int d) {       
    int r = id / W + dr[d], c = id % W + dc[d];
    return (r >= 0 && r < H && c >= 0 && c < W) ? r * W + c : -1;
}

void setPath(int id, int o, int l) {
    trail.push_back({1, id, oth[id], plen[id]});
    oth[id] = o; plen[id] = l;
}

bool setEdge(int id, int d, int v) {
    if (e[id][d] == v) return true;
    if (e[id][d] != -1) return false;
    int n = nb(id, d);
    if (v == 1) {
        if (deg[id] == 2 || deg[n] == 2) return false;       
        int ea = oth[id], eb = oth[n];
        if (ea == n) {                                          
            if (plen[id] != cells || closed) return false;     
            trail.push_back({2, 0, 0, 0}); closed = true;
        } else {
            int L = plen[id] + plen[n];
            setPath(ea, eb, L); setPath(eb, ea, L);
        }
    }
    trail.push_back({0, id, d, 0});
    e[id][d] = v; e[n][(d + 2) % 4] = v;
    if (v == 1) { deg[id]++; deg[n]++; }
    q.push_back(id); q.push_back(n);
    if (v == 1 && !closed) {                                  
        int a = oth[id] == id ? id : oth[id];
        int b = oth[a];
        if (plen[a] < cells)
            for (int k = 0; k < 4; k++)
                if (nb(a, k) == b && e[a][k] == -1 && !setEdge(a, k, 0)) return false;
    }
    return true;
}

void undoTo(size_t mark) {
    while (trail.size() > mark) {
        Change ch = trail.back(); trail.pop_back();
        if (ch.kind == 0) {
            int id = ch.id, d = ch.a, n = nb(id, d);
            if (e[id][d] == 1) { deg[id]--; deg[n]--; }
            e[id][d] = -1; e[n][(d + 2) % 4] = -1;
        } else if (ch.kind == 1) { oth[ch.id] = ch.a; plen[ch.id] = ch.b; }
        else closed = false;
    }
}

int candMask(int id) {        
    int m = 0;
    for (int s = 0; s < 6; s++) {
        bool ok = true;
        for (int d = 0; d < 4 && ok; d++)
            if (e[id][d] != -1 && e[id][d] != CONN[s][d]) ok = false;
        if (ok) m |= 1 << s;
    }
    return m;
}

bool propagate() {
    while (!q.empty()) {
        int id = q.back(); q.pop_back();
        if (g[id / W][id % W] == '#') continue;
        int m = candMask(id);
        if (!m) return false;
        for (int d = 0; d < 4; d++) {
            if (e[id][d] != -1) continue;
            int all1 = 1, all0 = 1;
            for (int s = 0; s < 6; s++) if (m >> s & 1) { if (CONN[s][d]) all0 = 0; else all1 = 0; }
            if ((all1 || all0) && !setEdge(id, d, all1 ? 1 : 0)) return false;
        }
    }
    return true;
}

bool solve() {
    if (!propagate()) { q.clear(); return false; }
    int best = -1, bk = 7;                                      
    for (int id = 0; id < H * W; id++) {
        if (g[id / W][id % W] == '#') continue;
        int k = __builtin_popcount(candMask(id));
        if (k > 1 && k < bk) { bk = k; best = id; if (k == 2) break; }
    }
    if (best == -1) return closed;                             
    int m = candMask(best);
    for (int s = 0; s < 6; s++) {
        if (!(m >> s & 1)) continue;
        size_t mark = trail.size();
        bool ok = true;
        for (int d = 0; d < 4 && ok; d++) ok = setEdge(best, d, CONN[s][d]);
        if (ok && solve()) return true;
        q.clear(); undoTo(mark);
    }
    return false;
}

int main(int argc, char** argv) {
    ifstream file(argc > 1 ? argv[1] : "input.txt");
    if (!file) { cout << "can't open input\n"; return 1; }
    string line;
    while (getline(file, line)) if (!line.empty()) g.push_back(line);
    H = g.size(); W = g[0].size(); cells = 0;
    e.assign(H * W, {-1, -1, -1, -1});
    deg.assign(H * W, 0); plen.assign(H * W, 1); oth.resize(H * W);
    for (int id = 0; id < H * W; id++) oth[id] = id;            

    for (int id = 0; id < H * W; id++) {
        bool wall = g[id / W][id % W] == '#';
        if (!wall) cells++;
        for (int d = 0; d < 4; d++) {
            int n = nb(id, d);
            if (n == -1 || wall || g[n / W][n % W] == '#') e[id][d] = 0;
        }
    }
    for (int id = 0; id < H * W; id++) {
        size_t s = SHAPES.find(g[id / W][id % W]);
        if (s != string::npos)
            for (int d = 0; d < 4; d++)
                if (!setEdge(id, d, CONN[s][d])) { cout << "bad input\n"; return 1; }
        q.push_back(id);
    }

    if (!solve()) { cout << "no solution\n"; return 1; }

    ll total = 0;
    for (int id = 0; id < H * W; id++) {
        int r = id / W, c = id % W;
        if (g[r][c] == '#') continue;
        int s = __builtin_ctz(candMask(id));
        g[r][c] = SHAPES[s];
        total += (ll)COST[s] * (1 + r + 1000LL * c);
    }
    if (argc > 2) for (auto& row : g) cout << row << "\n";
    cout << total << "\n";
    return 0;
}
