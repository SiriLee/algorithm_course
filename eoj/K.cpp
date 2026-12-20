#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n) {
        vector<int> c(n);
        for (int i = 0; i < n; i++) cin >> c[i];

        vector<long long> ans(n + 1, 0);
        vector<int> cnt(n + 1, 0);

        for (int l = 0; l < n; l++) {
            fill(cnt.begin(), cnt.end(), 0);
            int bestColor = INT_MAX;
            int bestCnt = 0;
            for (int r = l; r < n; r++) {
                int col = c[r];
                cnt[col]++;
                if (cnt[col] > bestCnt || (cnt[col] == bestCnt && col < bestColor)) {
                    bestCnt = cnt[col];
                    bestColor = col;
                }
                ans[bestColor]++;
            }
        }

        for (int i = 1; i <= n; i++) {
            if (i > 1) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}
