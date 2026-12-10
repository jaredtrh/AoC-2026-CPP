#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    
    vector<string> mainboard;
    string row;
    while (cin >> row) {
        mainboard.push_back(move(row));
    }
    int n = mainboard.size();
    int m = mainboard[0].size();

    auto getoptions = [&](int i, int j) -> vector<char> {
        bool topconn = i > 0 && (mainboard[i - 1][j] == '|' || mainboard[i - 1][j] == 'F' || mainboard[i - 1][j] == '7');
        bool bottomconn = i + 1 < n && (mainboard[i + 1][j] == '|' || mainboard[i + 1][j] == 'J' || mainboard[i + 1][j] == 'L');
        bool leftconn = j > 0 && (mainboard[i][j - 1] == '-' || mainboard[i][j - 1] == 'F' || mainboard[i][j - 1] == 'L');
        bool rightconn = j + 1 < m && (mainboard[i][j + 1] == '-' || mainboard[i][j + 1] == 'J' || mainboard[i][j + 1] == '7');
        bool topblk = i == 0 || mainboard[i - 1][j] == '-' || mainboard[i - 1][j] == 'J' || mainboard[i - 1][j] == 'L' || mainboard[i - 1][j] == '#';
        bool bottomblk = i + 1 == n || mainboard[i + 1][j] == '-' || mainboard[i + 1][j] == 'F' || mainboard[i + 1][j] == '7' || mainboard[i + 1][j] == '#';
        bool leftblk = j == 0 || mainboard[i][j - 1] == '|' || mainboard[i][j - 1] == 'J' || mainboard[i][j - 1] == '7' || mainboard[i][j - 1] == '#';
        bool rightblk = j + 1 == m || mainboard[i][j + 1] == '|' || mainboard[i][j + 1] == 'F' || mainboard[i][j + 1] == 'L' || mainboard[i][j + 1] == '#';
        vector<char> options;
        if (!(topblk || bottomblk || leftconn || rightconn)) options.push_back('|');
        if (!(topconn || bottomconn || leftblk || rightblk)) options.push_back('-');
        if (!(topblk || bottomconn || leftblk || rightconn)) options.push_back('J');
        if (!(topblk || bottomconn || leftconn || rightblk)) options.push_back('L');
        if (!(topconn || bottomblk || leftblk || rightconn)) options.push_back('7');
        if (!(topconn || bottomblk || leftconn || rightblk)) options.push_back('F');
        return options;
    };
    auto getadj = [&](int i, int j) -> array<pair<int, int>, 2> {
        switch (mainboard[i][j]) {
            case '|': return {{{i - 1, j}, {i + 1, j}}};
            case '-': return {{{i, j - 1}, {i, j + 1}}};
            case 'F': return {{{i + 1, j}, {i, j + 1}}};
            case '7': return {{{i + 1, j}, {i, j - 1}}};
            case 'L': return {{{i - 1, j}, {i, j + 1}}};
            case 'J': return {{{i - 1, j}, {i, j - 1}}};
            default: assert(false);
        }
    };

    queue<pair<int, int>> q;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (mainboard[i][j] == '.') {
                q.emplace(i, j);
            }
        }
    }
    while (!q.empty()) {
        auto [i, j] = q.front(); q.pop();
        for (const auto& [ni, nj] : {
            make_pair(i - 1, j), make_pair(i + 1, j), make_pair(i, j - 1), make_pair(i, j + 1)
        }) {
            if (ni < 0 || ni >= n || nj < 0 || nj >= m || mainboard[ni][nj] != '.') continue;
            auto options = getoptions(ni, nj);
            if (options.size() == 1) {
                mainboard[ni][nj] = options[0];
                q.emplace(ni, nj);
            }
        }
    }

    vector<int> dsu(n * m, -1);
    vector<pair<int, int>> dsuhistory;
    auto dsufind = [&](auto&& self, int i) -> int {
        return dsu[i] < 0 ? i : self(self, dsu[i]);
    };
    auto dsuunion = [&](int i, int j) -> bool {
        i = dsufind(dsufind, i);
        j = dsufind(dsufind, j);
        if (i == j) return true;
        if (dsu[i] < dsu[j]) swap(i, j);
        dsuhistory.emplace_back(i, dsu[i]);
        dsuhistory.emplace_back(j, dsu[j]);
        dsu[i] += dsu[j];
        dsu[j] = i;
        return false;
    };
    auto dsurollback = [&](int t) -> void {
        while (dsuhistory.size() > t) {
            auto [i, x] = dsuhistory.back(); dsuhistory.pop_back();
            dsu[i] = x;
        }
    };

    int total = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (mainboard[i][j] == '#') continue;
            total += 1;
            if (mainboard[i][j] == '.') continue;
            for (auto [ni, nj] : getadj(i, j)) {
                if (ni < 0 || ni >= n || nj < 0 || nj >= m || mainboard[ni][nj] == '.') continue;
                dsuunion(ni * m + nj, i * m + j);
            }
        }
    }

    auto dfs = [&](auto&& self, int i, int j) -> bool {
        if (i == n) return true;
        if (j == m) return self(self, i + 1, 0);
        if (mainboard[i][j] != '.') return self(self, i, j + 1);

        int t = dsuhistory.size();
        for (char c : getoptions(i, j)) {
            mainboard[i][j] = c;
            bool ok = true;
            for (auto [ni, nj] : getadj(i, j)) {
                if (ni < 0 || ni >= n || nj < 0 || nj >= m || mainboard[ni][nj] == '.') continue;
                if (dsuunion(ni * m + nj, i * m + j)) {
                    if (-dsu[dsufind(dsufind, i * m + j)] == total) return true;
                    ok = false;
                    break;
                }
            }
            if (ok) {
                if (self(self, i, j + 1)) return true;
            }
            dsurollback(t);
        }
        mainboard[i][j] = '.';
        return false;
    };
    assert(dfs(dfs, 0, 0));

    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            ll fact = 1 + i + j * 1000;
            int t = 0;
            switch (mainboard[i][j]) {
                case '|': t = 2; break;
                case '-': t = 3; break;
                case 'F': t = 5; break;
                case '7': t = 7; break;
                case 'L': t = 11; break;
                case 'J': t = 13; break;
                default: break;
            }
            ans += t * fact;
        }
    }
    cout << ans << "\n";
}