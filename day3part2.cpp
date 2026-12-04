#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    
    vector<string> grid;
    string row;
    while (cin >> row) {
        grid.push_back(move(row));
    }
    int n = grid.size();
    int m = grid[0].size();

    auto check = [&](int i, int j) {
        return i >= 0 && i < n && j >= 0 && j < m && grid[i][j] == '#';
    };
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == '.') continue;
            for (int di = 0; i + di < n; ++di) {
                for (int dj = 1; j + dj < m; ++dj) {
                    if (di == 0 && dj == 0) continue;
                    ans += check(i + di, j + dj) && check(i - dj, j + di) && check(i + di - dj, j + dj + di);
                }
            }
        }
    }
    cout << ans << "\n";
}