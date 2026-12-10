#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    vector<vector<string>> regions = {{}};
    string line;
    while (getline(cin, line)) {
        if (line.empty()) {
            regions.emplace_back();
            continue;
        }
        regions.back().push_back(move(line));
    }

    ll ans = 1;
    for (const auto& region : regions) {
        int n = region.size();
        int m = region[0].size();
        
        queue<pair<int, int>> q;
        vector<vector<char>> vis(n, vector<char>(m));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (region[i][j] == '@') {
                    vis[i][j] = true;
                    q.emplace(i, j);
                }
            }
        }
        int moves = 0;
        int d = 0;
        while (!q.empty()) {
            for (int rep = q.size(); rep > 0; --rep) {
                auto [i, j] = q.front(); q.pop();
                if (region[i][j] == 'S') {
                    moves += d;
                    continue;
                }
                for (auto [ni, nj] : {make_pair(i - 1, j), make_pair(i + 1, j), make_pair(i, j - 1), make_pair(i, j + 1)}) {
                    if (ni < 0 || ni >= n || nj < 0 || nj >= m || region[ni][nj] == '#' || vis[ni][nj]) continue;
                    vis[ni][nj] = true;
                    q.emplace(ni, nj);
                }
            }
            d += 1;
        }
        ans *= moves;
    }
    cout << ans << "\n";
}