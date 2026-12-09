const int N = 2e5 + 5;

int p[2 * N], sz[2 * N];
int U[N], V[N], n;
vector<int> st;
bool bad;

void init(int _n) {
    n = _n;
    bad = false;
    st.clear();
    for (int i = 1; i <= 2 * n; i++) p[i] = i, sz[i] = 1;
}

int find(int v) {
    while (v != p[v]) v = p[v];
    return v;
}

void unite(int u, int v) {
    u = find(u), v = find(v);
    if (u == v) return;
    if (sz[u] < sz[v]) swap(u, v);
    p[v] = u;
    sz[u] += sz[v];
    st.push_back(v);
}

void add(int idx) {
    if (bad) return;
    int u = U[idx], v = V[idx];
    if (find(u) == find(v)) {
        bad = true;
        return;
    }
    unite(u, v + n);
    unite(u + n, v);
}

void rollback(int snap) {
    while ((int)st.size() > snap) {
        int v = st.back();
        st.pop_back();
        sz[p[v]] -= sz[v];
        p[v] = v;
    }
}
