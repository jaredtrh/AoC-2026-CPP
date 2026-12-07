#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    vector<tuple<string, int, int>> at;
    vector<tuple<string, int, int, string>> from;
    vector<tuple<string, string, string>> between;
    unordered_map<string, int> id;
    int m = 0;
    
    string line;
    while (getline(cin, line)) {
        if (line.find("at") != string::npos) {
            int i = line.find(" is at ");
            string a = line.substr(0, i);
            string coords = line.substr(i + 7);
            int comma = coords.find(',');
            int x = stoi(coords.substr(0, comma));
            int y = stoi(coords.substr(comma + 1));
            at.emplace_back(a, x, y);
            if (!id.count(a)) id[a] = m++;
        } else if (line.find("from") != string::npos) {
            int i = line.find(" is ");
            int j = line.find(" from ");
            string a = line.substr(0, i);
            string delta = line.substr(i + 4, j - (i + 4));
            int comma = delta.find(',');
            int dx = stoi(delta.substr(0, comma));
            int dy = stoi(delta.substr(comma + 1));
            string b = line.substr(j + 6);
            from.emplace_back(a, dx, dy, b);
            if (!id.count(a)) id[a] = m++;
            if (!id.count(b)) id[b] = m++;
        } else {
            int i = line.find(" is between ");
            int j = line.find(" and ");
            string a = line.substr(0, i);
            string b = line.substr(i + 12, j - (i + 12));
            string c = line.substr(j + 5);
            between.emplace_back(a, b, c);
            if (!id.count(a)) id[a] = m++;
            if (!id.count(b)) id[b] = m++;
            if (!id.count(c)) id[c] = m++;
        }
    }
    int n = at.size() + from.size() + between.size();
    
    vector<int> valx(m), valy(m);
    const double eps = 1e-12;
    auto gauss = [n, m, eps](vector<vector<double>>& mat) {
        int r = 0;
        for (int c = 0; c <= m; ++c) {
            int p = r;
            while (p < n && abs(mat[p][c]) <= eps) p += 1;
            if (p == n) continue;
            swap(mat[r], mat[p]);
            double x = mat[r][c];
            for (int j = c; j <= m; ++j) {
                mat[r][j] /= x;
            }
            for (int i = 0; i < n; ++i) {
                if (i == r) continue;
                double x = mat[i][c];
                for (int j = c; j <= m; ++j) {
                    mat[i][j] -= x * mat[r][j];
                }
            }
            r += 1;
        }
    };
    {
        vector<vector<double>> mat;
        for (const auto& [a, x, y] : at) {
            mat.emplace_back(m + 1);
            int i = id[a];
            mat.back()[i] = 1;
            mat.back()[m] = x;
        }
        for (const auto& [a, dx, dy, b] : from) {
            mat.emplace_back(m + 1);
            int i = id[a];
            int j = id[b];
            mat.back()[i] = 1;
            mat.back()[j] = -1;
            mat.back()[m] = dx;
        }
        for (const auto& [a, b, c] : between) {
            mat.emplace_back(m + 1);
            int i = id[a];
            int j = id[b];
            int k = id[c];
            mat.back()[i] = 2;
            mat.back()[j] = -1;
            mat.back()[k] = -1;
        }
        gauss(mat);
        for (int i = 0; i < n; ++i) {
            int p = 0;
            while (p < m && abs(mat[i][p]) <= eps) p += 1;
            if (p == m || abs(mat[i][p] - 1) > eps) continue;
            bool zero = true;
            for (int j = p + 1; j < m; ++j) {
                if (abs(mat[i][j]) > eps) {
                    zero = false;
                    break;
                }
            }
            if (zero) {
                valx[p] = round(mat[i][m]);
            }
        }
    }
    {
        vector<vector<double>> mat;
        for (const auto& [a, x, y] : at) {
            mat.emplace_back(m + 1);
            int i = id[a];
            mat.back()[i] = 1;
            mat.back()[m] = y;
        }
        for (const auto& [a, dx, dy, b] : from) {
            mat.emplace_back(m + 1);
            int i = id[a];
            int j = id[b];
            mat.back()[i] = 1;
            mat.back()[j] = -1;
            mat.back()[m] = dy;
        }
        for (const auto& [a, b, c] : between) {
            mat.emplace_back(m + 1);
            int i = id[a];
            int j = id[b];
            int k = id[c];
            mat.back()[i] = 2;
            mat.back()[j] = -1;
            mat.back()[k] = -1;
        }
        gauss(mat);
        for (int i = 0; i < n; ++i) {
            int p = 0;
            while (p < m && abs(mat[i][p]) <= eps) p += 1;
            if (p == m || abs(mat[i][p] - 1) > eps) continue;
            bool zero = true;
            for (int j = p + 1; j < m; ++j) {
                if (abs(mat[i][j]) > eps) {
                    zero = false;
                    break;
                }
            }
            if (zero) {
                valy[p] = round(mat[i][m]);
            }
        }
    }
    int i = id["X"];
    cout << valx[i] << "," << valy[i] << endl;
}