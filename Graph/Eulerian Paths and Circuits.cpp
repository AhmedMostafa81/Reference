/*
====================================================================
  EULERIAN PATH & CIRCUIT (Undirected Graph - Hierholzer)
====================================================================
Conditions (all edges must be in 1 connected component):
  - Circuit : all nodes have even degree.
  - Path    : 0 or 2 nodes have odd degree (starts at an odd node).
  - Supports: multiedges, self-loops, 0-based & 1-based graphs.

Complexity:
  - Time  : O(N + M)
  - Space : O(N + M)

Use cases & tricks:
  - Domino chaining, drawing a graph without lifting the pen.
  - Lex smallest path: sort each g[u] descending before solve().
  - Fixed start S: check (odd == 2 ? (g[S].size() & 1) : !g[S].empty()),
    then set root = S.
  - Usage: EulerUndir eu(n); eu.add(u, v); eu.solve(false);
====================================================================
*/

struct EulerUndir {
    int n, m = 0;
    vector<vector<pair<int, int>>> g; // {to, edge_id}
    vector<int> nodes, edges;

    EulerUndir(int n) : n(n), g(n + 1) {}

    void add(int u, int v) {
        g[u].push_back({v, m});
        g[v].push_back({u, m});
        m++;
    }

    // circuit = false -> path (or circuit if exists)
    // circuit = true  -> circuit only
    bool solve(bool circuit = false) {
        nodes.clear(); edges.clear();
        if (m == 0) return true;

        int odd = 0, root = -1;
        for (int i = 0; i <= n; i++) {
            if (g[i].size() & 1) odd++, root = i;
        }
        if (odd > 2 || (circuit && odd)) return false;
        if (root == -1) {
            for (int i = 0; i <= n; i++)
                if (!g[i].empty()) { root = i; break; }
        }

        vector<char> used(m, 0);
        vector<pair<int, int>> st = {{root, -1}};
        nodes.reserve(m + 1); edges.reserve(m);

        while (!st.empty()) {
            int u = st.back().first;
            while (!g[u].empty() && used[g[u].back().second]) g[u].pop_back();
            if (!g[u].empty()) {
                auto [v, id] = g[u].back();
                g[u].pop_back();
                used[id] = 1;
                st.push_back({v, id});
            } else {
                nodes.push_back(u);
                if (st.back().second != -1) edges.push_back(st.back().second);
                st.pop_back();
            }
        }

        if ((int)edges.size() != m) return false;
        reverse(nodes.begin(), nodes.end());
        reverse(edges.begin(), edges.end());
        return true;
    }
};

//===================================================================


/*
====================================================================
  EULERIAN PATH & CIRCUIT (Directed Graph - Hierholzer)
====================================================================
Conditions (all edges must be in 1 connected component):
  - Circuit : in[u] == out[u] for all nodes.
  - Path    : all in == out, OR exactly one node has out - in == 1
              (start) and one node has in - out == 1 (end).
  - Supports: multiedges, self-loops, 0-based & 1-based graphs.

Complexity:
  - Time  : O(N + M)
  - Space : O(N + M)

Use cases & tricks:
  - Word chaining (nodes = first/last letters, edges = words).
  - String reconstruction from k-mers (nodes = (k-1)-mers).
  - De Bruijn sequences.
  - Lex smallest path: sort each g[u] descending before solve().
  - Fixed start S: check (s_cnt == 1 ? root == S : out[S] > 0),
    then set root = S.
  - Usage: EulerDir eu(n); eu.add(u, v); eu.solve(false);
====================================================================
*/

struct EulerDir {
    int n, m = 0;
    vector<vector<pair<int, int>>> g; // {to, edge_id}
    vector<int> in, out, nodes, edges;

    EulerDir(int n) : n(n), g(n + 1), in(n + 1), out(n + 1) {}

    void add(int u, int v) {
        g[u].push_back({v, m++});
        out[u]++; in[v]++;
    }

    // circuit = false -> path (or circuit if exists)
    // circuit = true  -> circuit only
    bool solve(bool circuit = false) {
        nodes.clear(); edges.clear();
        if (m == 0) return true;

        int s_cnt = 0, e_cnt = 0, root = -1;
        for (int i = 0; i <= n; i++) {
            int d = out[i] - in[i];
            if (abs(d) > 1) return false;
            if (d == 1) s_cnt++, root = i;
            if (d == -1) e_cnt++;
        }
        if (s_cnt > 1 || e_cnt > 1) return false;
        if (circuit && (s_cnt || e_cnt)) return false;
        if (root == -1) {
            for (int i = 0; i <= n; i++)
                if (out[i]) { root = i; break; }
        }

        vector<pair<int, int>> st = {{root, -1}};
        nodes.reserve(m + 1); edges.reserve(m);

        while (!st.empty()) {
            int u = st.back().first;
            if (!g[u].empty()) {
                auto [v, id] = g[u].back();
                g[u].pop_back();
                st.push_back({v, id});
            } else {
                nodes.push_back(u);
                if (st.back().second != -1) edges.push_back(st.back().second);
                st.pop_back();
            }
        }

        if ((int)edges.size() != m) return false;
        reverse(nodes.begin(), nodes.end());
        reverse(edges.begin(), edges.end());
        return true;
    }
};
