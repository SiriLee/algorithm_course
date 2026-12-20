#include <bits/stdc++.h>
using namespace std;

struct Interval {
    int a, b, c;
};

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n) : n(n), bit(n + 1, 0) {}
    void add(int idx, int val) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += val;
    }
    int sum(int idx) const {
        int res = 0;
        for (; idx > 0; idx -= idx & -idx) res += bit[idx];
        return res;
    }
    int rangeSum(int l, int r) const {
        if (l > r) return 0;
        return sum(r) - sum(l - 1);
    }
};

struct DSU {
    vector<int> parent;
    DSU(int n) : parent(n + 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }
    void erase(int x) {
        parent[x] = find(x - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<Interval> seg(n);
    int maxB = 0;
    for (auto &s : seg) {
        cin >> s.a >> s.b >> s.c;
        maxB = max(maxB, s.b);
    }

    sort(seg.begin(), seg.end(), [](const Interval &x, const Interval &y) {
        if (x.b != y.b) return x.b < y.b;
        return x.a < y.a;
    });

    // Positions are 0..maxB, shifted by +1 so that 0 is the "none" sentinel.
    Fenwick fw(maxB + 1);
    DSU dsu(maxB + 1);

    int ans = 0;
    for (const auto &s : seg) {
        int L = s.a + 1;
        int R = s.b + 1;
        int have = fw.rangeSum(L, R);
        int need = s.c - have;
        while (need > 0) {
            int pos = dsu.find(R);  // rightmost still-unselected position <= R
            fw.add(pos, 1);
            dsu.erase(pos);
            ans++;
            need--;
        }
    }

    cout << ans << '\n';
    return 0;
}
