


// Bi connected == block cut tree

/*
 * Block-Cut Tree (Round-Square Tree) | Time & Space: O(N + M)
 *
 * What is a BCC (Block)?
 * - A maximal subgraph with no internal articulation point (removing any 1 vertex
 *   keeps it connected), OR a single bridge edge (2 vertices).
 *
 * Tree Structure (max 2*N nodes):
 * - Round nodes (1..n):     original graph vertices.
 * - Square nodes (n+1..cur): BCCs (bct[id] stores all vertices in that BCC).
 * - Bipartite tree: edges ONLY go between Round <-> Square (alternating path: R-S-R-S).
 *
 * Key Properties:
 * - Vertex u (1..n) is an articulation point iff bct[u].size() > 1 (others are leaves).
 * - Square id (> n) is a bridge iff bct[id].size() == 2 (assuming no parallel edges).
 * - Isolated vertices stay as nodes 1..n with degree 0.
 *
 * Use Cases (for simple paths u -> v in the original graph):
 * 1. Must visit w   <=> Round node w is on path(u, v) in bct.
 * 2. Can visit w    <=> Round node w is adjacent to any Square node on path(u, v) in bct.
 * 3. Path queries   <=> Assign values to Square nodes (e.g. min/max of its vertices)
 *                       and run LCA / HLD / Tree DP on bct.
 */

const int N = 2e5 + 5;
int dfn[N], low[N], tim, cur;
vector<int> gr[N], bct[2 * N], st;

void tarjan(int node) {
    dfn[node] = low[node] = ++tim;
    st.push_back(node);

    for (int ch : gr[node]) {
        if (!dfn[ch]) {
            tarjan(ch);
            low[node] = min(low[node], low[ch]);
            if (low[ch] >= dfn[node]) {
                ++cur;
                bct[cur].push_back(node);
                bct[node].push_back(cur);
                int x;
                do {
                    x = st.back();
                    st.pop_back();
                    bct[cur].push_back(x);
                    bct[x].push_back(cur);
                } while (x != ch);
            }
        } else {
            low[node] = min(low[node], dfn[ch]);
        }
    }
}

void build_bct(int n) {
    tim = 0;
    cur = n;
    for (int node = 1; node <= n; ++node) {
        if (!dfn[node]) {
            st.clear();
            tarjan(node);
        }
    }
}
// =========================================================


const int N = ;
int dfn[N], lowlink[N], tim = 0;
stack<int> st;
bool inS[N], art[N];
vector<vector<int>> comp;   
vector<int> gr[N];

void tarjan(int node, int par) {               
    dfn[node] = lowlink[node] = ++tim;
    st.push(node);
    inS[node] = true;
    int cnt = 0;

    for (const int& ch : gr[node]) {          
        if (ch == par) continue;

        if (!dfn[ch]) {
            tarjan(ch, node);
            lowlink[node] = min(lowlink[node], lowlink[ch]);

            if (lowlink[ch] >= dfn[node]) {
                if (node != par) art[node] = true;
                comp.push_back({node});
                while (comp.back().back() != ch)
                    comp.back().push_back(st.top()), st.pop();
            }
            ++cnt;
        }
        else if (inS[ch])
            lowlink[node] = min(lowlink[node], dfn[ch]);
    }
    if (cnt > 1 && node == par)
        art[node] = true;

}

vector<vector<int>> new_gr(2 * N);
int ID[N];

signed main() {

    // input
    
    
    
    for (int node = 1; node <= n; ++node)
        if (!dfn[node])
            tarjan(node, node);

    int cur = 1;
    // articulation points
    for (int node = 1; node <= n; ++node)
        if (art[node])
            ID[node] = cur++;
    // components
    for (const vector<int>& v : comp) {
        for (const int& node : v) {
            if (art[node]) {
                new_gr[cur].push_back(ID[node]);
                new_gr[ID[node]].push_back(cur);
            }
            else ID[node] = cur;
        }
        ++cur;
    }
   
}










