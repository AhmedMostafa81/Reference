// State: dp[u][k] = answer for subtree of u using size k
// (For multi-state DP, just add another dimension: dp[N][K_MAX][2] and nxt[K_MAX][2])
ll dp[N][K_MAX], nxt[K_MAX];
int sz[N];

void dfs(int u, int p) {
    sz[u] = 1;

    // Base case for node u alone:
    // - Connected subtree (counting): dp[u][1] = 1
    // - Any subset (counting):        dp[u][0] = 1, dp[u][1] = 1
    // - Min/Max problem:              init with +INF/-INF, set dp[u][0] = 0, dp[u][1] = val[u]
    dp[u][1] = 1;

    for (int v : adj[u]) {
        if (v == p) continue;

        // 1) Solve child first
        dfs(v, u);

        // 2) Clear global temp array only up to new size (NOT up to K)
        int nsz = min(K, sz[u] + sz[v]);
        for (int i = 0; i <= nsz; i++) nxt[i] = 0; // use INF / -INF for min/max

        // 3) Optimized merge
        // Use i = 1 if size 0 is invalid (e.g. connected subtrees)
        // TIP: For simple 1D DP where j >= 1, you can skip `nxt` and loop `i` backwards in-place
        for (int i = 0; i <= sz[u]; i++) {
            if (!dp[u][i]) continue; // use `== INF` for min/max

            // Option A: Don't take anything from child v
            // (Skip this line if j = 0 already represents "taking 0 from v")
            nxt[i] = (nxt[i] + dp[u][i]) % MOD;

            // Option B: Merge with child v
            // Start j = 0 if taking 0 from v has a cost/way in dp[v][0]
            for (int j = 1; j <= min(K - i, sz[v]); j++) {
                if (!dp[v][j]) continue;

                // Counting: nxt[i + j] = (nxt[i + j] + dp[u][i] * dp[v][j]) % MOD;
                // Min/Max:  nxt[i + j] = min(nxt[i + j], dp[u][i] + dp[v][j]);
                nxt[i + j] = (nxt[i + j] + dp[u][i] * dp[v][j]) % MOD;
            }
        }

        // 4) Copy back and update size AFTER loops
        for (int i = 0; i <= nsz; i++) dp[u][i] = nxt[i];
        sz[u] = nsz;
    }

    // Optional: collect global answer if u can be the root of the answer
    for (int i = 1; i <= sz[u]; i++)
        ans[i] = (ans[i] + dp[u][i]) % MOD;
}
