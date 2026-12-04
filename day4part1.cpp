#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    
    int ans = 0;
    string barcode;
    while (cin >> barcode) {
        for (int len = 1;; ++len) {
            string s = barcode.substr(0, len);
            bool ok = true;
            for (int i = len; i < barcode.size(); ++i) {
                int j = i % len;
                if (s[j] != barcode[i] && s[j] != '?' && barcode[i] != '?') {
                    ok = false;
                    break;
                }
                if (s[j] == '?') {
                    s[j] = barcode[i];
                }
            }
            if (ok) {
                ans += len;
                break;
            }
        }
    }
    cout << ans << "\n";
}