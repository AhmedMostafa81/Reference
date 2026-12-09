/*

Dominator Tree: A rooted tree built from a Directed Graph with a fixed source S,
where each node's parent is its Immediate Dominator (idom).

A node u dominates v if every path from S to v must pass through u 
(equivalently, u is an ancestor of v in the Dominator Tree).

*/


struct DominatorTree {
    int n, T = 0;
    vector<vector<int>> adj, radj, bucket, tree;
    vector<int> tin, rev, par, sdom, dom, idom, dsu, best;

    DominatorTree(int n) : n(n) {
        adj = radj = bucket = tree = vector<vector<int>>(n + 1);
        tin = rev = par = sdom = dom = idom = dsu = best = vector<int>(n + 1);
    }

    void add_edge(int u, int v) { adj[u].push_back(v); }

    void dfs(int u) {
        tin[u] = ++T;
        rev[T] = u;
        sdom[T] = best[T] = dsu[T] = T;
        for (int v : adj[u]) {
            if (!tin[v]) {
                dfs(v);
                par[tin[v]] = tin[u];
            }
            // Store reversed edges in DFS time (auto-skips unreachable nodes)
            radj[tin[v]].push_back(tin[u]);
        }
    }

    // Returns the DSU root of u.
    // Updates best[u] = node with smallest sdom on path from u up to (NOT including) the root.
    int find(int u) {
        if (dsu[u] == u) return u;
        int p = dsu[u];
        if (dsu[p] == p) return p; // stop before root so root is excluded from best[u]
        int r = find(p);
        if (sdom[best[p]] < sdom[best[u]]) best[u] = best[p];
        return dsu[u] = r;
    }

    int eval(int u) {
        find(u);
        return best[u];
    }

    void build(int root) {
        dfs(root);
        for (int w = T; w >= 2; --w) {
            // 1. Compute semi-dominator using already-processed subtrees
            for (int v : radj[w])
                sdom[w] = min(sdom[w], sdom[eval(v)]);

            bucket[sdom[w]].push_back(w);
            dsu[w] = par[w]; // link w to its DFS parent

            // 2. For nodes v with sdom[v] == par[w], the path (sdom[v], v] is now linked
            for (int v : bucket[par[w]]) {
                int u = eval(v);
                // If sdom[u] < sdom[v], then idom[v] = idom[u] (resolved in step 3)
                dom[v] = (sdom[u] < sdom[v]) ? u : par[w];
            }
            bucket[par[w]].clear();
        }
        // 3. Resolve deferred idoms in top-down DFS order (dom[w] < w is already final)
        for (int w = 2; w <= T; ++w)
            if (dom[w] != sdom[w]) dom[w] = dom[dom[w]];

        // 4. Convert DFS times back to original node IDs
        idom[root] = root;
        for (int w = 2; w <= T; ++w) {
            idom[rev[w]] = rev[dom[w]];
            tree[rev[dom[w]]].push_back(rev[w]);
        }
    }
};
 // Example

DominatorTree dt(n);
// add edges...
dt.build(1);

// Traverse the final tree using dt.tree[u]
auto dfs_tree = [&](auto&& self, int u) -> void {
    sz[u] = 1;
    for (int v : dt.tree[u]) {
        self(self, v);
        sz[u] += sz[v];
    }
};
dfs_tree(dfs_tree, 1);
