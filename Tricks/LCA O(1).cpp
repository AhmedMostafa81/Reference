  LCA O(1)


struct LCA {
    int n;
    vector<vector<int>> adj, st;
    vector<int> dep, fir, tour;

    LCA(int n) : n(n), adj(n), dep(n), fir(n) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int min_dep(int u, int v) { return dep[u] < dep[v] ? u : v; }

    void dfs(int u, int p, int d) {
        dep[u] = d;
        fir[u] = tour.size();
        tour.push_back(u);
        for (int v : adj[u]) {
            if (v != p) {
                dfs(v, u, d + 1);
                tour.push_back(u);
            }
        }
    }

    void build(int root = 0) {
        tour.clear();
        tour.reserve(2 * n);
        dfs(root, -1, 0);
        int m = tour.size(), K = __lg(m) + 1;
        st.assign(K, vector<int>(m));
        st[0] = tour;
        for (int j = 1; j < K; j++)
            for (int i = 0; i + (1 << j) <= m; i++)
                st[j][i] = min_dep(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
    }

    int lca(int u, int v) {
        int l = fir[u], r = fir[v];
        if (l > r) swap(l, r);
        int j = __lg(r - l + 1);
        return min_dep(st[j][l], st[j][r - (1 << j) + 1]);
    }

    int dist(int u, int v) {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }
};
