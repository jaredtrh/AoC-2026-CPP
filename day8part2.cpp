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
        ll lo = 0;
        ll hi = 1000000000;
        while (hi - lo > 1) {
            ll mid = (lo + hi) / 2;
            if (i < n + mid * (mid + 1) / 2) {
                hi = mid;
            } else {
                lo = mid;
            }
        }
        return self(self, hi + n + hi * (hi + 1) / 2 - 2 - i);
    };
    for (ll i = start; i < start + length; ++i) {
        cout << get(get, i);
    }
    cout << "\n";
}