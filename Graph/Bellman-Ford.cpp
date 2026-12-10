/*
 * Bellman-Ford: Find & Print Any Negative Cycle
 *
 * Time:  O(N * M)  (Passes up to N <= 2500, M <= 5000)
 * Space: O(N + M)
 *
 * Notes:
 * - Uses long long to prevent overflow.
 * - Initialized with d(n, 0) to detect ANY negative cycle in the graph.
 * - For single-source v: change d(n, 0) to d(n, INF); d[v] = 0;
 *   and check (d[a] < INF && d[a] + w < d[b]).
 * - Early exit (if x == -1 break) speeds up when no negative cycle exists.
 *
 * Use Cases:
 * 1. Shortest path with negative weights (single-source version).
 * 2. Detecting & printing a negative cycle.
 * 3. Arbitrage (currency exchange): use weight = -log(rate).
 * 4. Difference constraints (x_b - x_a <= w): add edge a -> b with weight w.
 * 5. Min mean weight cycle: binary search mid, subtract mid from all weights.
 */

struct Edge { int a, b; long long w; };

void solve() {
    vector<long long> d(n, 0);
    vector<int> p(n, -1);
    int x = -1;

    for (int i = 0; i < n; ++i) {
        x = -1;
        for (auto& [a, b, w] : edges) {
            if (d[a] + w < d[b]) {
                d[b] = d[a] + w;
                p[b] = a;
                x = b;
            }
        }
        if (x == -1) break;
    }

    if (x == -1) {
        cout << "NO\n";
        return;
    }

    for (int i = 0; i < n; ++i) x = p[x];

    vector<int> cyc;
    for (int u = x; ; u = p[u]) {
        cyc.push_back(u);
        if (u == x && cyc.size() > 1) break;
    }
    reverse(cyc.begin(), cyc.end());

    cout << "YES\n";
    for (int u : cyc) cout << u << ' ';
}
