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
    cout << grid[n / 2][m / 2] << "\n";
}