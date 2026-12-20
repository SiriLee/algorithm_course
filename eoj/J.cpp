#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    if (!(cin >> s >> t)) return 0;

    string a = s, b = t;
    if (a > b) swap(a, b);
    int L = (int)a.size();

    int i = 0;
    while (i < L && a[i] == b[i]) i++;

    string res;

    if (i < L && b[i] - a[i] >= 2) {
        // Directly pick a character strictly between a[i] and b[i].
        res = a.substr(0, i);
        res.push_back(char(a[i] + 1));
        res += string(L - i - 1, 'A');
    } else {
        // b[i] == a[i] + 1. Try to stay at a[i] and make the suffix larger.
        int p = L - 1;
        while (p > i && a[p] == 'Z') p--;
        if (p > i) {
            res = a.substr(0, p);
            res.push_back(char(a[p] + 1));
            res += string(L - p - 1, 'A');
        } else {
            // Suffix of a is all 'Z'; use b[i] and make the suffix smaller.
            res = a.substr(0, i);
            res.push_back(b[i]);
            res += string(L - i - 1, 'A');
        }
    }

    cout << res << '\n';
    return 0;
}
