const int N = 1e5 + 5;
vector<int> gr[N], new_gr[N], st;
int low[N], dfn[N], col[N], df, cl;
vector<pair<int, int>> br;

void tar(int u, int p) {
    low[u] = dfn[u] = ++df;
    st.push_back(u);
    bool skip = false;
    for (int v : gr[u]) {
        if (v == p && !skip) { skip = true; continue; }
        if (!dfn[v]) {
            tar(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u]) br.push_back({u, v});
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        cl++;
        while (true) {
            int x = st.back(); st.pop_back();
            col[x] = cl;
            if (x == u) break;
        }
    }
}







cin >> n >> m;
df = cl = 0;
br.clear();
for (int i = 1; i <= n; i++) {
    gr[i].clear();
    new_gr[i].clear();
    dfn[i] = 0;
}
for (int i = 0; i < m; i++) {
    int u, v; cin >> u >> v;
    gr[u].push_back(v);
    gr[v].push_back(u);
}

for (int i = 1; i <= n; i++)
    if (!dfn[i]) tar(i, -1);

for (auto [u, v] : br) {
    new_gr[col[u]].push_back(col[v]);
    new_gr[col[v]].push_back(col[u]);
}
