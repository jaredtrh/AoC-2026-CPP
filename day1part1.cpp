#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    unordered_map<int, int> freq;
    int id;
    while (cin >> id) {
        freq[id] += 1;
    }
    assert(freq.size() >= 3);

    vector<pair<int, int>> ids;
    for (const auto& [id, cnt] : freq) {
        ids.emplace_back(cnt, id);
    }
    nth_element(ids.rbegin(), ids.rend() - 3, ids.rend());
    int ans = ids[0].second * ids[1].second * ids[2].second;
    cout << ans << "\n";
}