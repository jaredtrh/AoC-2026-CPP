#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll inf = numeric_limits<ll>::max();

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    
    vector<char> rooms;
    const int alpha = 128;
    array<vector<string>, alpha> recursive, mundane;
    int n = 0;

    string line;
    while (getline(cin, line)) {
        char room = line[6];
        rooms.push_back(room);
        cin.ignore(1);
        while (getline(cin, line) && !line.empty()) {
            recursive[room].push_back(move(line));
        }
        while (getline(cin, line) && !line.empty()) {
            mundane[room].push_back(move(line));
        }
        cin.ignore(1);
        n = recursive[room].size();
    }

    const int m = 4;
    array<array<array<ll, m>, m>, alpha> dp = {};
    array<array<array<ll, m>, m>, alpha> ndp = {};
    array<pair<int, int>, m> edges = {{
        {0, n / 2}, {n - 1, n / 2}, {n / 2, 0}, {n / 2, n - 1}
    }};

    for (char c : rooms) {
        for (int e = 0; e < m; ++e) {
            const auto& [ei, ej] = edges[e];
            for (int f = 0; f < m; ++f) {
                dp[c][e][f] = inf;
            }
            
            queue<pair<int, int>> q;
            vector<vector<char>> vis(n, vector<char>(n));
            vis[ei][ej] = true;
            q.emplace(ei, ej);

            int d = 1;
            while (!q.empty()) {
                for (int rep = q.size(); rep > 0; --rep) {
                    auto [i, j] = q.front(); q.pop();
                    for (int f = 0; f < m; ++f) {
                        const auto& [fi, fj] = edges[f];
                        if (i == fi && j == fj) {
                            dp[c][e][f] = d;
                            break;
                        }
                    }
                    for (auto [ni, nj, f] : {
                        make_tuple(i - 1, j, 0), make_tuple(i + 1, j, 1),
                        make_tuple(i, j - 1, 2), make_tuple(i, j + 1, 3)
                    }) {
                        const auto& [fi, fj] = edges[f];
                        if (i == fi && j == fj) {
                            ndp[c][e][f] = d + 1;
                        }
                        if (ni < 0 || ni >= n || nj < 0 || nj >= n || mundane[c][ni][nj] == '#' || vis[ni][nj]) continue;
                        vis[ni][nj] = true;
                        q.emplace(ni, nj);
                    }
                }
                d += 1;
            }
        }
    }

    using node = tuple<ll, int, int, int>;
    auto cmp = [&](const node& lhs, const node& rhs) {
        return get<0>(lhs) > get<0>(rhs);
    };
    for (int rep = 0; rep < 9; ++rep) {
        for (char cc : rooms) {
            for (int ee = 0; ee < m; ++ee) {
                const auto& [eei, eej] = edges[ee];
                for (int f = 0; f < m; ++f) {
                    ndp[cc][ee][f] = inf;
                }
                
                priority_queue<node, vector<node>, decltype(cmp)> pq(cmp);
                vector<vector<array<ll, 4>>> dist(n, vector<array<ll, 4>>(n, {inf, inf, inf, inf}));
                dist[eei][eej][ee] = 0;
                pq.emplace(0, eei, eej, ee);

                while (!pq.empty()) {
                    auto [d, i, j, e] = pq.top(); pq.pop();
                    if (d > dist[i][j][e]) continue;
                    int c = recursive[cc][i][j];
                    for (auto [ni, nj, f] : {
                        make_tuple(i - 1, j, 0), make_tuple(i + 1, j, 1),
                        make_tuple(i, j - 1, 2), make_tuple(i, j + 1, 3)
                    }) {
                        if (dp[c][e][f] >= inf) continue;
                        const auto& [fi, fj] = edges[f];
                        if (i == fi && j == fj) {
                            ndp[cc][ee][f] = min(ndp[cc][ee][f], d + dp[c][e][f]);
                        }
                        if (ni < 0 || ni >= n || nj < 0 || nj >= n) continue;
                        ll nd = d + dp[c][e][f];
                        int ne = f ^ 1;
                        if (nd < dist[ni][nj][ne]) {
                            dist[ni][nj][ne] = nd;
                            pq.emplace(nd, ni, nj, ne);
                        }
                    }
                }
            }
        }
        swap(dp, ndp);
    }
    
    cout << dp['T'][2][3] - 1 << "\n";
}