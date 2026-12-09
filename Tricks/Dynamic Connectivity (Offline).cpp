#include <bits/stdc++.h>
using namespace std;

struct RollbackDSU {
    vector<int> p; // negative = -size (root), non-negative = parent
    vector<pair<int, int>> st;
    int comps;

    RollbackDSU(int n = 0) : p(n + 1, -1), comps(n) {}

    int find(int u) {
        while (p[u] >= 0) u = p[u];
        return u;
    }

    int snap() { return st.size(); }

    bool unite(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return false;
        if (p[u] > p[v]) swap(u, v);
        st.push_back({v, p[v]});
        p[u] += p[v];
        p[v] = u;
        comps--;
        return true;
    }

    void rollback(int to) {
        while ((int)st.size() > to) {
            auto [v, szv] = st.back(); st.pop_back();
            p[p[v]] -= szv;
            p[v] = szv;
            comps++;
        }
    }
};

struct DynConn {
    using Edge = pair<int, int>;
    int q, sz;
    vector<vector<Edge>> tree;
    vector<int> ans;
    RollbackDSU dsu;

    DynConn(int n, int q) : q(q), sz(1), ans(q), dsu(n) {
        while (sz < q) sz <<= 1;
        tree.resize(2 * sz);
    }

    // Active during 0-indexed queries [l, r] inclusive
    void add(int l, int r, Edge e) {
        if (l > r || q == 0) return;
        for (l += sz, r += sz + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) tree[l++].push_back(e);
            if (r & 1) tree[--r].push_back(e);
        }
    }

    void dfs(int u, int l, int r) {
        if (l >= q) return;
        int s = dsu.snap();
        for (auto &[a, b] : tree[u]) dsu.unite(a, b);
        if (l == r) {
            ans[l] = dsu.comps;
        } else {
            int m = (l + r) >> 1;
            dfs(u << 1, l, m);
            dfs(u << 1 | 1, m + 1, r);
        }
        dsu.rollback(s);
    }

    void solve() {
        if (q > 0) dfs(1, 0, sz - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    map<pair<int, int>, vector<int>> active;
    vector<tuple<int, int, pair<int, int>>> intervals;
    int t = 0; // query counter (time compression)

    for (int i = 0; i < m; i++) {
        char op;
        cin >> op;
        if (op == '+') {
            int u, v; cin >> u >> v;
            if (u > v) swap(u, v);
            active[{u, v}].push_back(t);
        } else if (op == '-') {
            int u, v; cin >> u >> v;
            if (u > v) swap(u, v);
            auto &vec = active[{u, v}];
            if (vec.back() <= t - 1) intervals.push_back({vec.back(), t - 1, {u, v}});
            vec.pop_back();
        } else if (op == '?') {
            t++;
        }
    }

    DynConn dc(n, t);
    for (auto &[l, r, e] : intervals) dc.add(l, r, e);
    for (auto &[e, vec] : active)
        for (int start : vec)
            dc.add(start, t - 1, e);

    dc.solve();
    for (int x : dc.ans) cout << x << '\n';
}
