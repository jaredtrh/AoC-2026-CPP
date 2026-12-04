#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    string instructions; cin >> instructions;
    
    string waypoints = "roygbv";
    vector<int> freq(waypoints.size());
    for (char c : instructions) {
        freq[waypoints.find(c)] += 1;
    }
    
    int ans = freq[0] * waypoints.size();
    int j = waypoints.size();
    for (int i = waypoints.size() - 1; i > 0; --i) {
        if (freq[i] == 0) continue;
        ans += waypoints.size() - (j - i);
        ans += (freq[i] - 1) * waypoints.size();
        j = i;
    }
    cout << ans << "\n";
}