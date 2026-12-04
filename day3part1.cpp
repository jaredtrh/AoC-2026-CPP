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

    int ans = 0;
    for (int i = 1; i < n; ++i) {
        for (int j = 1; j < m; ++j) {
            if (grid[i][j] == '.') continue;
            for (int len = 1; len <= min(i, j); ++len) {
                ans += grid[i - len][j] == '#' && grid[i][j - len] == '#' && grid[i - len][j - len] == '#';
            }
        }
    }
    cout << ans << "\n";
}