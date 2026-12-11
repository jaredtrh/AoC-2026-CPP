#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    ll acc = 2026;
    
    string line;
    while (getline(cin, line)) {
        int p = line.size();
        if (int i = line.find(" if "); i != string::npos) {
            p = i;
            ll y = stoll(line.substr(i + 10));
            if (line.find('<') != string::npos) {
                if (acc >= y) continue;
            } else {
                if (acc <= y) continue;
            }
        }
        if (int i = line.find(" + "); i != string::npos) {
            ll x = stoll(line.substr(i + 3, p - (i + 3)));
            acc += x;
        } else {
            i = line.find(" - ");
            ll x = stoll(line.substr(6, i - 6));
            acc = x - acc;
        }
    }
    cout << acc << "\n";
}