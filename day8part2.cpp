#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    cin.ignore(5);
    string s; cin >> s;
    cin.ignore(16);
    ll start; cin >> start;
    cin.ignore(17);
    int length; cin >> length;
    start += 100000000000000ll - 1;
    int n = s.size();

    auto get = [&](auto&& self, ll i) {
        if (i < n) return s[i];
        ll len = 1;
        while (i >= n + len * (len + 1) / 2) len += 1;
        return self(self, len + n + len * (len + 1) / 2 - 2 - i);
    };
    for (ll i = start; i < start + length; ++i) {
        cout << get(get, i);
    }
    cout << "\n";
}