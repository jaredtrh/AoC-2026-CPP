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

    auto deduce = [&](int i, int j) -> char {
        bool topconn = i > 0 && (mainboard[i - 1][j] == '|' || mainboard[i - 1][j] == 'F' || mainboard[i - 1][j] == '7');
        bool bottomconn = i + 1 < n && (mainboard[i + 1][j] == '|' || mainboard[i + 1][j] == 'J' || mainboard[i + 1][j] == 'L');
        bool leftconn = j > 0 && (mainboard[i][j - 1] == '-' || mainboard[i][j - 1] == 'F' || mainboard[i][j - 1] == 'L');
        bool rightconn = j + 1 < m && (mainboard[i][j + 1] == '-' || mainboard[i][j + 1] == 'J' || mainboard[i][j + 1] == '7');
        bool topblk = i == 0 || mainboard[i - 1][j] == '-' || mainboard[i - 1][j] == 'J' || mainboard[i - 1][j] == 'L' || mainboard[i - 1][j] == '#';
        bool bottomblk = i + 1 == n || mainboard[i + 1][j] == '-' || mainboard[i + 1][j] == 'F' || mainboard[i + 1][j] == '7' || mainboard[i + 1][j] == '#';
        bool leftblk = j == 0 || mainboard[i][j - 1] == '|' || mainboard[i][j - 1] == 'J' || mainboard[i][j - 1] == '7' || mainboard[i][j - 1] == '#';
        bool rightblk = j + 1 == m || mainboard[i][j + 1] == '|' || mainboard[i][j + 1] == 'F' || mainboard[i][j + 1] == 'L' || mainboard[i][j + 1] == '#';
        if (topconn && bottomconn) return '|';
        if (topconn && leftconn) return 'J';
        if (topconn && rightconn) return 'L';
        if (leftconn && rightconn) return '-';
        if (bottomconn && leftconn) return '7';
        if (bottomconn && rightconn) return 'F';
        if (topblk && bottomblk) return '-';
        if (topblk && leftblk) return 'F';
        if (topblk && rightblk) return '7';
        if (leftblk && rightblk) return '|';
        if (bottomblk && leftblk) return 'L';
        if (bottomblk && rightblk) return 'J';
        return '.';
    };

    queue<pair<int, int>> q;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (mainboard[i][j] == '.') {
                mainboard[i][j] = deduce(i, j);
                if (mainboard[i][j] != '.') q.emplace(i, j);
            }
        }
    }
    while (!q.empty()) {
        auto [i, j] = q.front(); q.pop();
        for (const auto& [ni, nj] : {make_pair(i - 1, j), make_pair(i + 1, j), make_pair(i, j - 1), make_pair(i, j + 1)}) {
            if (ni < 0 || ni >= n || nj < 0 || nj >= m || mainboard[ni][nj] != '.') continue;
            mainboard[ni][nj] = deduce(ni, nj);
            if (mainboard[ni][nj] != '.') q.emplace(ni, nj);
        }
    }

    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int fact = 1 + i + j * 1000;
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