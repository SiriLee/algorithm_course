#include <bits/stdc++.h>
using namespace std;

// Incremental bipartite matching:
// left side = persons, right side = (door, time) slots.
// A person can use slot (door, t) if distance(person, door) <= t.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int Y, X;
        cin >> Y >> X;
        vector<string> grid(Y);
        for (int i = 0; i < Y; i++) cin >> grid[i];

        vector<pair<int, int>> doors, persons;
        for (int r = 0; r < Y; r++) {
            for (int c = 0; c < X; c++) {
                if (grid[r][c] == 'D') doors.push_back({r, c});
                else if (grid[r][c] == '.') persons.push_back({r, c});
            }
        }

        int P = (int)persons.size();
        int D = (int)doors.size();

        // dist[p][d] = steps from person p to door d through empty cells, -1 if unreachable.
        vector<vector<int>> dist(P, vector<int>(D, -1));
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        for (int d = 0; d < D; d++) {
            vector<vector<int>> gd(Y, vector<int>(X, -1));
            queue<pair<int, int>> q;
            auto [sr, sc] = doors[d];
            gd[sr][sc] = 0;
            q.push({sr, sc});
            while (!q.empty()) {
                auto [r, c] = q.front();
                q.pop();
                for (int k = 0; k < 4; k++) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr < 0 || nr >= Y || nc < 0 || nc >= X) continue;
                    if (grid[nr][nc] != '.') continue;
                    if (gd[nr][nc] != -1) continue;
                    gd[nr][nc] = gd[r][c] + 1;
                    q.push({nr, nc});
                }
            }
            for (int p = 0; p < P; p++) {
                auto [pr, pc] = persons[p];
                dist[p][d] = gd[pr][pc];
            }
        }

        bool possible = true;
        int maxDist = 0;
        for (int p = 0; p < P; p++) {
            int best = INT_MAX;
            for (int d = 0; d < D; d++) {
                if (dist[p][d] != -1) best = min(best, dist[p][d]);
            }
            if (best == INT_MAX) {
                possible = false;
                break;
            }
            maxDist = max(maxDist, best);
        }

        if (!possible) {
            cout << "impossible\n";
            continue;
        }
        if (P == 0) {
            cout << 0 << '\n';
            continue;
        }

        // For each door, persons sorted by distance (ascending) for fast prefix iteration.
        vector<vector<int>> byDoor(D);
        for (int d = 0; d < D; d++) {
            for (int p = 0; p < P; p++) {
                if (dist[p][d] != -1) byDoor[d].push_back(p);
            }
            sort(byDoor[d].begin(), byDoor[d].end(),
                 [&](int x, int y) { return dist[x][d] < dist[y][d]; });
        }

        // Slot ids: for time t (1-based) and door d -> slot = (t-1)*D + d.
        int maxT = maxDist + P;
        int totalSlots = maxT * D;
        vector<int> matchSlot(totalSlots, -1);  // slot -> person
        vector<int> matchPerson(P, -1);         // person -> slot
        vector<int> visPerson(P, 0);
        int stamp = 0;
        int matched = 0;

        // Try to find an augmenting path starting from the given (unmatched) slot.
        function<bool(int)> augment = [&](int slot) -> bool {
            int d = slot % D;
            int time = slot / D + 1;
            const auto &list = byDoor[d];
            for (int p : list) {
                if (dist[p][d] > time) break;
                if (visPerson[p] == stamp) continue;
                visPerson[p] = stamp;
                if (matchPerson[p] == -1 || augment(matchPerson[p])) {
                    matchPerson[p] = slot;
                    matchSlot[slot] = p;
                    return true;
                }
            }
            return false;
        };

        int answer = -1;
        for (int t = 1; t <= maxT && answer == -1; t++) {
            for (int d = 0; d < D; d++) {
                int slot = (t - 1) * D + d;
                stamp++;
                if (augment(slot)) matched++;
            }
            if (matched == P) answer = t;
        }

        if (answer == -1) cout << "impossible\n";
        else cout << answer << '\n';
    }
    return 0;
}
