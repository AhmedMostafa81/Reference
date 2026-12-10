#include <bits/stdc++.h>
using namespace std;

/*
===============================================================================
  PERSISTENT DSU TEMPLATE (Works for both 0-indexed and 1-indexed graphs)
===============================================================================

WHICH ONE SHOULD YOU USE?

1) PartiallyPersistentDSU  (Linear History - FASTER & SMALLER)
   - Use when: All unions happen in one timeline (time 1, 2, 3, ... or
     non-decreasing edge weights), and you only QUERY past times.
   - You CANNOT branch off an old version and make new unions there.
   - Time:  O(log N) per unite, find, same, size_at, components_at, first_time.
   - Space: O(N) total (very fast, almost zero overhead).

2) PersistentDSU  (Branching History - FULL PERSISTENCE)
   - Use when: You need to go back to ANY old version `ver` and perform
     new unions from it, creating a version tree.
   - Built on a Persistent Segment Tree (array) using union-by-size.
   - Time:  O(log^2 N) per find / same / size_of / unite.
   - Space: O(Q log N) nodes (no build() needed; default node 0 means "-1").

IMPORTANT RULE FOR BOTH:
   - Never use path compression! Both rely on union-by-size so tree height
     stays O(log N) without mutating past paths.
===============================================================================
*/

// ----------------------------------------------------------------------------
// 1. PARTIALLY PERSISTENT DSU
// ----------------------------------------------------------------------------
struct PartiallyPersistentDSU {
    static constexpr int INF = INT_MAX;
    int cur_t = 0;
    vector<int> par, sz, tim;
    vector<vector<pair<int, int>>> hist; // hist[u] = {time, size} when u grew
    vector<pair<int, int>> comps;        // {time, component count}

    PartiallyPersistentDSU(int n) : par(n + 1), sz(n + 1, 1), tim(n + 1, INF), hist(n + 1) {
        iota(par.begin(), par.end(), 0);
        for (int i = 0; i <= n; i++) hist[i].push_back({-INF, 1});
        comps.push_back({-INF, n});
    }

    // Find root of u at time t. O(log N)
    int find(int u, int t) const {
        while (par[u] != u && tim[u] <= t) u = par[u];
        return u;
    }

    // Check if u and v are connected at time t. O(log N)
    bool same(int u, int v, int t) const {
        return find(u, t) == find(v, t);
    }

    // Unite u and v at time t.
    // Leave t = -1 for auto time (1, 2, 3, ...).
    // If passing custom t (like edge weight), t MUST be non-decreasing!
    // Returns the timestamp used. O(log N)
    int unite(int u, int v, int t = -1) {
        if (t == -1) t = ++cur_t;
        else cur_t = t;
        while (par[u] != u) u = par[u];
        while (par[v] != v) v = par[v];
        if (u == v) return t;
        if (sz[u] < sz[v]) swap(u, v);
        par[v] = u;
        tim[v] = t;
        sz[u] += sz[v];
        hist[u].push_back({t, sz[u]});
        comps.push_back({t, comps.back().second - 1});
        return t;
    }

    // Size of u's component at time t. O(log N)
    int size_at(int u, int t) const {
        u = find(u, t);
        auto it = upper_bound(hist[u].begin(), hist[u].end(), make_pair(t, INF));
        return prev(it)->second;
    }

    // Total number of connected components at time t. O(log N)
    int components_at(int t) const {
        auto it = upper_bound(comps.begin(), comps.end(), make_pair(t, INF));
        return prev(it)->second;
    }

    // Earliest time (or min max-edge-weight) when u and v became connected.
    // Returns 0 if u == v, and -1 if they are never connected. O(log N)
    int first_time(int u, int v) const {
        int ans = 0;
        while (u != v) {
            if (par[u] == u && par[v] == v) return -1;
            if (tim[u] < tim[v]) { ans = tim[u]; u = par[u]; }
            else                 { ans = tim[v]; v = par[v]; }
        }
        return ans;
    }
};

// ----------------------------------------------------------------------------
// 2. FULLY PERSISTENT DSU
// ----------------------------------------------------------------------------
struct PersistentDSU {
    // Persistent array storing parent/size in ONE value:
    //   val < 0  -> node is a root, component size = -val
    //   val >= 0 -> node's parent is val
    struct Node { int l, r, val; };

    int n;
    vector<Node> tr;
    vector<int> roots; // roots[ver] = segment tree root for version `ver`
    vector<int> comps; // comps[ver] = number of components in version `ver`

    // Pass max_ops (number of unite calls) if known to reserve memory & speed up.
    PersistentDSU(int n, int max_ops = 0) : n(n) {
        if (max_ops > 0) tr.reserve(max_ops * 42 + 5);
        tr.push_back({0, 0, -1}); // node 0 = default unmodified state (val = -1)
        roots.push_back(0);       // version 0 = initial empty graph
        comps.push_back(n);
    }

    // Iterative point query on persistent array. O(log N)
    int get(int id, int pos) const {
        int l = 0, r = n;
        while (l < r) {
            if (!id) return -1;
            int m = (l + r) >> 1;
            if (pos <= m) id = tr[id].l, r = m;
            else          id = tr[id].r, l = m + 1;
        }
        return id ? tr[id].val : -1;
    }

    // Point update returning new node index. Safe against vector reallocation. O(log N)
    int upd(int id, int l, int r, int pos, int v) {
        Node nd = tr[id];
        int cur = (int)tr.size();
        tr.push_back(nd);
        if (l == r) { tr[cur].val = v; return cur; }
        int m = (l + r) >> 1;
        if (pos <= m) { int c = upd(tr[cur].l, l, m, pos, v); tr[cur].l = c; }
        else          { int c = upd(tr[cur].r, m + 1, r, pos, v); tr[cur].r = c; }
        return cur;
    }

    // Returns {root, component_size} of u at version `ver`. O(log^2 N)
    pair<int, int> find(int ver, int u) const {
        int rt = roots[ver], p;
        while ((p = get(rt, u)) >= 0) u = p;
        return {u, -p};
    }

    // Check if u and v are connected in version `ver`. O(log^2 N)
    bool same(int ver, int u, int v) const {
        return find(ver, u).first == find(ver, v).first;
    }

    // Size of u's component in version `ver`. O(log^2 N)
    int size_of(int ver, int u) const {
        return find(ver, u).second;
    }

    // Number of connected components in version `ver`. O(1)
    int components(int ver) const {
        return comps[ver];
    }

    // Clone version `ver` without changes. Returns new version id. O(1)
    int copy_ver(int ver) {
        roots.push_back(roots[ver]);
        comps.push_back(comps[ver]);
        return (int)roots.size() - 1;
    }

    // Unite u and v starting from version `ver`.
    // Always creates and returns a new version id (even if already connected). O(log^2 N)
    int unite(int ver, int u, int v) {
        auto [ru, su] = find(ver, u);
        auto [rv, sv] = find(ver, v);
        if (ru == rv) return copy_ver(ver);
        if (su < sv) swap(ru, rv), swap(su, sv);
        int rt = upd(roots[ver], 0, n, ru, -(su + sv));
        rt = upd(rt, 0, n, rv, ru);
        roots.push_back(rt);
        comps.push_back(comps[ver] - 1);
        return (int)roots.size() - 1;
    }
};

/*
===============================================================================
  READY-TO-USE APPLICATIONS (Copy-paste patterns)
===============================================================================

// --- APP 1: Min-Max Edge Weight on Any Path (Bottleneck / Kruskal) ---
// Given undirected weighted graph, answer Q queries:
// "What is the minimum possible max-edge-weight on a path from u to v?"
void app_min_max_path(int n, vector<array<int, 3>> edges) {
    // edges = {weight, u, v}
    sort(edges.begin(), edges.end());
    PartiallyPersistentDSU dsu(n);
    for (auto [w, u, v] : edges) dsu.unite(u, v, w); // pass weight as time!

    // Answer query (u, v) in O(log N) without binary search:
    int ans = dsu.first_time(1, n); // -1 if disconnected
}

// --- APP 2: Time-Travel Connectivity & Size Queries ---
// Edges are added at t = 1, 2, ..., m. Answer queries about any past time t.
void app_past_queries(int n, vector<pair<int, int>> edges) {
    PartiallyPersistentDSU dsu(n);
    for (auto [u, v] : edges) dsu.unite(u, v); // auto time: 1, 2, ...

    bool ok  = dsu.same(1, 5, 3);     // connected at time 3?
    int  sz  = dsu.size_at(1, 3);     // size of node 1's component at time 3
    int  cnt = dsu.components_at(3);  // total components at time 3
    int  t0  = dsu.first_time(1, 5);  // first time 1 and 5 became connected
}

// --- APP 3: Branching Versions (Fully Persistent DSU) ---
// Standard problem (e.g. Library Checker - Persistent Unionfind):
// Start at version 0. Query i uses version k_i to either unite or check.
void app_branching(int n, int q) {
    PersistentDSU dsu(n, q);
    // Example:
    int v1 = dsu.unite(0, 1, 2);      // branch from v0 -> creates v1
    int v2 = dsu.unite(0, 2, 3);      // branch from v0 again -> creates v2
    bool a = dsu.same(v1, 1, 3);      // false (v1 doesn't have edge 2-3)
    bool b = dsu.same(v2, 2, 3);      // true
    int  s = dsu.size_of(v2, 2);      // 2
    int  c = dsu.components(v2);      // n - 1
}
*/
