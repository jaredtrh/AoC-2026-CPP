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
        vector<vector<int>> gdist(n, vector<int>(m, n * m));

        vector<int> start, goal;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (region[i][j] == '@') {
                    start.push_back(i * m + j);
                } else if (region[i][j] == 'S') {
                    goal.push_back(i * m + j);
                    gdist[i][j] = 0;
                    q.emplace(i, j);
                }
            }
        }

        while (!q.empty()) {
            auto [i, j] = q.front(); q.pop();
            for (auto [ni, nj] : {make_pair(i - 1, j), make_pair(i + 1, j), make_pair(i, j - 1), make_pair(i, j + 1)}) {
                if (region[ni][nj] == '#') continue;
                if (gdist[i][j] + 1 < gdist[ni][nj]) {
                    gdist[ni][nj] = gdist[i][j] + 1;
                    q.emplace(ni, nj);
                }
            }
        }

        auto cmp = [](const pair<int, vector<int>>& lhs, const pair<int, vector<int>>& rhs) {
            return lhs.first > rhs.first;
        };
        priority_queue<pair<int, vector<int>>, vector<pair<int, vector<int>>>, decltype(cmp)> pq(cmp);
        map<vector<int>, int> hdist, dist;
        int h = 0;
        for (int x : start) {
            int i = x / m;
            int j = x % m;
            h = max(h, gdist[i][j]);
        }
        pq.emplace(h, start);
        hdist[start] = h;
        dist[start] = 0;
        int moves = 0;
        vector<int> nv(start.size());
        while (!pq.empty()) {
            auto [h, v] = pq.top(); pq.pop();
            if (h < hdist[v]) continue;
            int d = dist[v];
            if (v == goal) {
                moves = d;
                break;
            }
            for (auto [di, dj] : {make_pair(-1, 0), make_pair(1, 0), make_pair(0, -1), make_pair(0, 1)}) {
                int nh = 0;
                for (int k = 0; k < v.size(); ++k) {
                    int i = v[k] / m;
                    int j = v[k] % m;
                    int ni = i + di;
                    int nj = j + dj;
                    if (region[ni][nj] == '#') {
                        ni = i;
                        nj = j;
                    }
                    nv[k] = ni * m + nj;
                    nh = max(nh, gdist[ni][nj]);
                }
                int nd = d + 1;
                nh += nd;
                if (!hdist.count(nv) || nh < hdist[nv]) {
                    hdist[nv] = nh;
                    dist[nv] = nd;
                    pq.emplace(nh, nv);
                }
            }
        }
        ans *= moves;
    }
    cout << ans << "\n";
}