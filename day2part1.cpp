#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    string instructions; cin >> instructions;
    
    string waypoints = "roygbv";
    int ans = 0;
    char prv = 'r';
    for (char c : instructions) {
        if (c == prv) {
            ans += waypoints.size();
        } else {
            ans += (waypoints.find(c) - waypoints.find(prv) + waypoints.size()) % waypoints.size();
            prv = c;
        }
    }
    cout << ans << "\n";
}