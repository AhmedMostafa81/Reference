using ll = long long;
const ll INF = 1e18;

// 0-indexed graph: adj[u] = {v, weight}
// Time: O(3^K * N + 2^K * M log N), Space: O(2^K * N)
vector<vector<ll>> steiner_tree(int n, const vector<vector<pair<int, ll>>>& adj,
                                const vector<int>& term) {
    int k = term.size();
    int full = 1 << k;
    vector<vector<ll>> dp(full, vector<ll>(n, INF));
    for (int i = 0; i < k; i++) dp[1 << i][term[i]] = 0;

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;

    for (int mask = 1; mask < full; mask++) {
        // 1. Merge two disjoint subtrees meeting at node u
        for (int sub = (mask - 1) & mask; sub > (mask ^ sub); sub = (sub - 1) & mask) {
            int other = mask ^ sub;
            for (int u = 0; u < n; u++)
                dp[mask][u] = min(dp[mask][u], dp[sub][u] + dp[other][u]);
        }

        // 2. Extend the tree along edges (multi-source Dijkstra)
        for (int u = 0; u < n; u++)
            if (dp[mask][u] < INF) pq.push({dp[mask][u], u});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dp[mask][u]) continue;
            for (auto [v, w] : adj[u]) {
                if (d + w < dp[mask][v]) {
                    dp[mask][v] = d + w;
                    pq.push({d + w, v});
                }
            }
        }
    }
    return dp;
}

// Usage for standard Minimum Steiner Tree:
// auto dp = steiner_tree(n, adj, term);
// ll ans = (term.empty() ? 0 : *min_element(dp.back().begin(), dp.back().end()));
