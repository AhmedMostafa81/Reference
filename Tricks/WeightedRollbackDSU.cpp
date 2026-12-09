struct WeightedRollbackDSU {
    using ll = long long;
    vector<int> p;             // < 0: -size (root), >= 0: parent
    vector<ll> diff;           // x[u] - x[p[u]]
    vector<pair<int, int>> st; // {v, old_p[v]}, or {-1, 0} for contradiction
    int comps, bad;

    WeightedRollbackDSU(int n = 0) : p(n + 1, -1), diff(n + 1, 0), comps(n), bad(0) {}

    // returns {root, x[u] - x[root]}
    pair<int, ll> find(int u) {
        ll d = 0;
        while (p[u] >= 0) d += diff[u], u = p[u];
        return {u, d};
    }

    int snap() { return st.size(); }

    // adds x[u] - x[v] = c
    bool unite(int u, int v, ll c) {
        auto [ru, du] = find(u);
        auto [rv, dv] = find(v);
        if (ru == rv) {
            if (du - dv != c) {
                bad++;
                st.push_back({-1, 0});
                return false;
            }
            return true;
        }
        // w = x[rv] - x[ru] = (x[u] - x[ru]) - (x[v] - x[rv]) - c
        ll w = du - dv - c;
        if (p[ru] > p[rv]) swap(ru, rv), w = -w;
        st.push_back({rv, p[rv]});
        p[ru] += p[rv];
        p[rv] = ru;
        diff[rv] = w;
        comps--;
        return true;
    }

    void rollback(int to) {
        while ((int)st.size() > to) {
            auto [v, szv] = st.back(); st.pop_back();
            if (v == -1) { bad--; continue; }
            p[p[v]] -= szv;
            p[v] = szv;
            diff[v] = 0;
            comps++;
        }
    }
};
