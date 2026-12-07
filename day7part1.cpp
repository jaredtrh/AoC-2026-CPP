#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    unordered_map<string, pair<int, int>> loc;
    unordered_map<string, vector<tuple<int, int, string>>> from;
    unordered_map<string, vector<pair<string, string>>> between;
    
    string line;
    while (getline(cin, line)) {
        if (line.find("at") != string::npos) {
            int i = line.find(" is at ");
            string a = line.substr(0, i);
            string coords = line.substr(i + 7);
            int comma = coords.find(',');
            int x = stoi(coords.substr(0, comma));
            int y = stoi(coords.substr(comma + 1));
            loc[a] = {x, y};
        } else if (line.find("from") != string::npos) {
            int i = line.find(" is ");
            int j = line.find(" from ");
            string a = line.substr(0, i);
            string delta = line.substr(i + 4, j - (i + 4));
            int comma = delta.find(',');
            int dx = stoi(delta.substr(0, comma));
            int dy = stoi(delta.substr(comma + 1));
            string b = line.substr(j + 6);
            from[a].emplace_back(dx, dy, b);
        } else {
            int i = line.find(" is between ");
            int j = line.find(" and ");
            string a = line.substr(0, i);
            string b = line.substr(i + 12, j - (i + 12));
            string c = line.substr(j + 5);
            between[a].emplace_back(b, c);
        }
    }
    
    auto dfs = [&](auto&& self, const string& a) {
        if (auto it = loc.find(a); it != loc.end()) return it->second;
        loc[a] = {-1, -1};
        for (const auto& [dx, dy, b] : from[a]) {
            const auto& [bx, by] = self(self, b);
            if (bx != -1) {
                loc[a] = {bx + dx, by + dy};
                return loc[a];
            }
        }
        for (const auto& [b, c] : between[a]) {
            const auto& [bx, by] = self(self, b);
            const auto& [cx, cy] = self(self, c);
            if (bx != -1 && cx != -1) {
                loc[a] = {(bx + cx) / 2, (by + cy) / 2};
                return loc[a];
            }
        }
        return make_pair(-1, -1);
    };
    auto [x, y] = dfs(dfs, "SHOVEL");
    cout << x << "," << y << "\n";
}