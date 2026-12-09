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

int H, W;
vector<string> g;
vector<vector<array<int, 4>>> e;   

bool inside(int r, int c) { return r >= 0 && r < H && c >= 0 && c < W; }


bool setEdge(int r, int c, int d, int v) {
    if (e[r][c][d] == v) return false;
    e[r][c][d] = v;
    int nr = r + dr[d], nc = c + dc[d];
    if (inside(nr, nc)) e[nr][nc][(d + 2) % 4] = v;
    return true;
}


vector<int> candidates(int r, int c) {
    vector<int> res;
    for (int s = 0; s < 6; s++) {
        bool ok = true;
        for (int d = 0; d < 4 && ok; d++)
            if (e[r][c][d] != -1 && e[r][c][d] != CONN[s][d]) ok = false;
        if (ok) res.push_back(s);
    }
    return res;
}

int main(int argc, char** argv) {
    ifstream file(argc > 1 ? argv[1] : "input.txt");
    if (!file) { cout << "can't open input\n"; return 1; }
    string line;
    while (getline(file, line)) if (!line.empty()) g.push_back(line);
    H = g.size(); W = g[0].size();
    e.assign(H, vector<array<int, 4>>(W, {-1, -1, -1, -1}));


    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++) {
            char ch = g[r][c];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (!inside(nr, nc) || g[nr][nc] == '#' || ch == '#') e[r][c][d] = 0;
            }
            size_t s = SHAPES.find(ch);
            if (s != string::npos)
                for (int d = 0; d < 4; d++) setEdge(r, c, d, CONN[s][d]);
        }


    bool changed = true;
    while (changed) {
        changed = false;
        for (int r = 0; r < H; r++)
            for (int c = 0; c < W; c++) {
                if (g[r][c] != '.') continue;
                vector<int> cand = candidates(r, c);
                if (cand.empty()) continue;            
                for (int d = 0; d < 4; d++) {
                    if (e[r][c][d] != -1) continue;
                    int v = CONN[cand[0]][d];
                    bool same = true;
                    for (int s : cand) if (CONN[s][d] != v) same = false;
                    if (same) changed |= setEdge(r, c, d, v);
                }
            }
    }


    ll total = 0;
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++) {
            if (g[r][c] == '.') {
                vector<int> cand = candidates(r, c);
                if (cand.size() == 1) g[r][c] = SHAPES[cand[0]];
            }
            size_t s = SHAPES.find(g[r][c]);
            if (s != string::npos) total += (ll)COST[s] * (1 + r + 1000LL * c);
        }

    if (argc > 2) for (auto& row : g) cout << row << "\n";   
    cout << total << "\n";
    return 0;
}
