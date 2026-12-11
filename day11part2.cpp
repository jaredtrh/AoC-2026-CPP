#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);

    vector<pair<ll, ll>> partition = {{-1000000000000000000ll, 0}, {1000000000000000000ll, 1}};
    auto mergepartitions = [](const vector<pair<ll, ll>>& lhs, const vector<pair<ll, ll>>& rhs) {
        vector<pair<ll, ll>> res;
        int i = 0;
        int j = 0;
        while (i < lhs.size() && j < rhs.size()) {
            if (lhs[i].first < rhs[j].first) {
                res.emplace_back(lhs[i].first, lhs[i].second + rhs[j].second);
                i += 1;
            } else if (lhs[i].first > rhs[j].first) {
                res.emplace_back(rhs[j].first, rhs[j].second + lhs[i].second);
                j += 1;
            } else {
                res.emplace_back(lhs[i].first, lhs[i].second + rhs[j].second);
                i += 1;
                j += 1;
            }
        }
        while (i < lhs.size()) {
            res.push_back(lhs[i]);
            i += 1;
        }
        while (j < rhs.size()) {
            res.push_back(rhs[j]);
            j += 1;
        }
        return res;
    };
    auto addpartition = [](vector<pair<ll, ll>>& partition, ll x) {
        for (auto& [pos, c] : partition) {
            pos += x;
        }
    };
    auto subpartition = [](vector<pair<ll, ll>>& partition, ll x) {
        reverse(partition.begin(), partition.end());
        ll lastc = 0;
        for (auto& [pos, c] : partition) {
            pos = x - pos - 1;
            swap(c, lastc);
        }
    };
    auto splitpartition = [](vector<pair<ll, ll>>& lhs, vector<pair<ll, ll>>& rhs, ll y) {
        ll c = 0;
        while (!lhs.empty() && lhs.back().first > y) {
            rhs.emplace_back(lhs.back());
            c = lhs.back().second;
            lhs.pop_back();
        }
        if (!lhs.empty() && lhs.back().first < y) {
            lhs.emplace_back(y, c);
        }
        rhs.emplace_back(y, 0);
        reverse(rhs.begin(), rhs.end());
    };
    
    string line;
    while (getline(cin, line)) {
        int p = line.size();
        bool lt = false;
        ll y = 0;
        bool cond = false;
        if (int i = line.find(" if "); i != string::npos) {
            p = i;
            lt = line.find('<') != string::npos;
            y = stoll(line.substr(i + 10));
            cond = true;
        }
        if (int i = line.find(" + "); i != string::npos) {
            ll x = stoll(line.substr(i + 3, p - (i + 3)));
            if (cond) {
                vector<pair<ll, ll>> other;
                if (lt) {
                    splitpartition(partition, other, y - 1);
                    addpartition(partition, x);
                } else {
                    splitpartition(partition, other, y);
                    addpartition(other, x);
                }
                partition = mergepartitions(partition, other);
            } else {
                addpartition(partition, x);
            }
        } else {
            i = line.find(" - ");
            ll x = stoll(line.substr(6, i - 6));
            if (cond) {
                vector<pair<ll, ll>> other;
                if (lt) {
                    splitpartition(partition, other, y - 1);
                    subpartition(partition, x);
                } else {
                    splitpartition(partition, other, y);
                    subpartition(other, x);
                }
                partition = mergepartitions(partition, other);
            } else {
                subpartition(partition, x);
            }
        }
    }
    
    auto lb = lower_bound(partition.begin(), partition.end(), make_pair(2026ll, 0ll));
    assert(lb != partition.end() && lb->first == 2026);
    cout << lb->second << "\n";
}