#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    
    vector<string> btns;
    string btn;
    while (cin >> btn) {
        btns.push_back(move(btn));
    }

    queue<int> q;
    q.push(0);
    unordered_set<int> s = {0};
    int ans = 0;
    int press = 0;
    while (!q.empty() && press <= 3) {
        for (int rep = q.size(); rep > 0; --rep) {
            int x = q.front(); q.pop();
            ans += x;
            for (const string& btn : btns) {
                int y = 0;
                if (btn == "[oct]") {
                    int p10 = 1;
                    for (int z = x; z > 0; z /= 8) {
                        y += p10 * (z % 8);
                        p10 *= 10;
                    }
                } else if (btn == "[bksp]") {
                    y = x / 10;
                } else if (btn[1] == '*') {
                    int a = stoi(btn.substr(2, btn.size() - 3));
                    y = x * a;
                } else if (btn[1] == '/') {
                    int a = stoi(btn.substr(2, btn.size() - 3));
                    y = x / a;
                } else if (btn[2] == '-') {
                    int a = btn[1] - '0';
                    int b = btn[4] - '0';
                    if (x == 0) {
                        if (a == 0) y = b;
                    } else {
                        int p10 = 1;
                        for (int z = x; z > 0; z /= 10) {
                            y += p10 * (z % 10 == a ? b : z % 10);
                            p10 *= 10;  
                        }
                    }
                } else {
                    int a = stoi(btn.substr(1, btn.size() - 2));
                    y = x;
                    for (int z = a; z > 0; z /= 10) {
                        y *= 10;
                    }
                    y += a;
                }
                if (s.insert(y).second) {
                    q.push(y);
                }
            }
        }
        press += 1;
    }
    cout << ans << "\n";
}