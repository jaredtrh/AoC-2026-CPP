#include <bits/stdc++.h>
using namespace std;

vector<string> split(const string& s, const string& delim) {
    vector<string> res;
    int pos = 0;
    while (true) {
        int nxt = s.find(delim, pos);
        if (nxt == string::npos) {
            res.push_back(s.substr(pos));
            break;
        }
        res.push_back(s.substr(pos, nxt - pos));
        pos = nxt + delim.size();
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    
    unordered_map<int, vector<int>> adj;
    string line;
    while (cin >> line) {
        int p = line.find('-');
        int id = stoi(line.substr(0, p));
        for (string s : split(line.substr(p + 1), ",")) {
            int jd = stoi(s);
            adj[id].push_back(jd);
            adj[jd].push_back(id);
        }
    }

    vector<vector<int>> grid = {{}};
    unordered_set<int> vis;
    auto dfs = [&](auto&& self, int id) {
        if (adj[id].size() != 3 && adj[id].size() != 2) return;
        if (vis.count(id)) return;
        vis.insert(id);
        grid[0].push_back(id);
        if (adj[id].size() == 2) return;
        for (int jd : adj[id]) {
            self(self, jd);
        }
    };
    for (const auto& [id, v] : adj) {
        if (v.size() == 2) {
            grid[0].push_back(id);
            vis.insert(id);
            dfs(dfs, v[0]);
            break;
        }
    }
    
    while (true) {
        const auto& row = grid.back();
        vector<int> v;
        for (int id : row) {
            for (int jd : adj[id]) {
                if (vis.count(jd)) continue;
                vis.insert(jd);
                v.push_back(jd);
                break;
            }
        }
        if (v.empty()) break;
        grid.push_back(move(v));
    }
    int n = grid.size();
    int m = grid[0].size();

    int ai = -1;
    int aj = -1;
    int bi = -1;
    int bj = -1;
    int ci = -1;
    int cj = -1;
    int di = -1;
    int dj = -1;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == 1) {
                ai = i;
                aj = j;
            } else if (grid[i][j] == 2) {
                bi = i;
                bj = j;
            } else if (grid[i][j] == 3) {
                ci = i;
                cj = j;
            } else if (grid[i][j] == 2026) {
                di = i;
                dj = j;
            }
        }
    }
    auto rot = [&]() {
        tie(ai, aj) = make_pair(m - 1 - aj, ai);
        tie(bi, bj) = make_pair(m - 1 - bj, bi);
        tie(ci, cj) = make_pair(m - 1 - cj, ci);
        tie(di, dj) = make_pair(m - 1 - dj, di);
        swap(n, m);
    };
    auto flip = [&]() {
        tie(ai, aj) = make_pair(ai, m - 1 - aj);
        tie(bi, bj) = make_pair(bi, m - 1 - bj);
        tie(ci, cj) = make_pair(ci, m - 1 - cj);
        tie(di, dj) = make_pair(di, m - 1 - dj);
    };
    auto check = [&]() {
        if (bi - ai == 29 - 47 && bj - aj == 59 - 30 && ci - ai == 56 - 47 && cj - aj == 35 - 30) {
            int oi = 47 - ai;
            int oj = 30 - aj;
            cout << oi + di << "," << oj + dj << "\n";
            return true;
        }
        return false;
    };
    if (check()) return 0;
    rot();
    if (check()) return 0;
    rot();
    if (check()) return 0;
    rot();
    if (check()) return 0;
    flip();
    if (check()) return 0;
    rot();
    if (check()) return 0;
    rot();
    if (check()) return 0;
    rot();
    if (check()) return 0;
    assert(false);
}