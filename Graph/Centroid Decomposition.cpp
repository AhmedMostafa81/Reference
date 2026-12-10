const int N = ;
vector<int>gr[N] , par(N);
int sz[N];
bool del[N];

void init_size(int node , int cur_par) {
    sz[node] = 0 ;
    if (del[node])
        return ;
    sz[node] = 1;
    for (auto ch:gr[node])
        if (ch != cur_par) {
            init_size(ch , node);
            sz[node] += sz[ch];
        }
}

int centroid(int node , int cur_par , int tot) {
    for (auto ch:gr[node])
        if (cur_par != ch)
            if (!del[ch] && sz[ch] > tot / 2)
                return centroid(ch , node , tot);
    return node;
}

void decomposition(int node , int cur_par) {
    init_size(node , -1);
    int x = centroid(node , -1 , sz[node]);
    par[x] = cur_par;
    del[x] = true;
    for (auto ch:gr[x])
        if (!del[ch])
            decomposition(ch , x);
}

void update(int node) {
    int t = node;
    while (~node) {
        // CODE
        node = par[node];
    }
}

int query(int node) {
    int t = node;
    while (~node) {
        // CODE        
        node = par[node];
    }
    return ;
}
--------------------------------------------------------------------

/*
 * Centroid Decomposition (Dynamic Distance Queries)
 * - Point update on node, query sum of nodes within distance <= k
 * - Time: O(N log N) build, O(log^2 N) update/query | Space: O(N log N)
 *
 * How DS and DS_par prevent overcounting:
 * - DS[x]     : stores all nodes in x's subtree, indexed by dist(u, x).
 * - DS_par[x] : stores all nodes in x's subtree, indexed by dist(u, par[x]).
 *
 * When querying from 'node' and climbing from child 'cur' to parent 'p':
 * - DS[p] gives ALL nodes in p's subtree within remaining distance (k - d).
 * - Problem: this also includes nodes inside 'cur's subtree (already handled,
 *   and going node -> p -> cur is a fake bounced path).
 * - Fix: subtract DS_par[cur] for the exact same (k - d). Because both trees
 *   use distance to 'p', DS_par[cur] cancels out 'cur's branch completely.
 */

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 100005, LOG = 20;

vector<int> gr[N];
int par[N], sz[N], lvl[N], dist[N][LOG];
bool del[N];

struct BIT {
    vector<ll> t;
    void init(int n) { t.assign(n + 2, 0); }
    void add(int i, ll v) {
        for (i++; i < (int)t.size(); i += i & -i) t[i] += v;
    }
    ll query(int i) {
        ll s = 0;
        for (i = min((int)t.size() - 1, i + 1); i > 0; i -= i & -i) s += t[i];
        return s;
    }
} DS[N], DS_par[N];

int centroid(int u, int p, int tot) {
    for (int ch : gr[u])
        if (ch != p && !del[ch] && sz[ch] > tot / 2)
            return centroid(ch, u, tot);
    return u;
}

// Computes dist[u][l], updates sz[] for child components,
// and finds max distances to size DS (md) and DS_par (mpd) tightly
void dfs(int u, int p, int d, int l, int &md, int &mpd) {
    sz[u] = 1;
    dist[u][l] = d;
    md = max(md, d);                      // max dist to current centroid x
    if (l) mpd = max(mpd, dist[u][l - 1]); // max dist to parent centroid par[x]
    for (int ch : gr[u]) if (ch != p && !del[ch]) {
        dfs(ch, u, d + 1, l, md, mpd);
        sz[u] += sz[ch];
    }
}

void build(int u, int p, int l) {
    int x = centroid(u, -1, sz[u]);
    par[x] = p, lvl[x] = l, del[x] = true;
    int md = 0, mpd = 0;
    dfs(x, -1, 0, l, md, mpd);
    DS[x].init(md);                  // indexes distances to x
    if (p != -1) DS_par[x].init(mpd); // indexes distances to par[x]
    for (int ch : gr[x]) if (!del[ch]) build(ch, x, l + 1);
}

void init_cd(int root = 1) {
    int a = 0, b = 0;
    dfs(root, -1, 0, 0, a, b); // initial sz[] before first centroid search
    build(root, -1, 0);
}

void update(int node, ll val) {
    DS[node].add(0, val); // distance from node to itself is 0
    for (int cur = node, l = lvl[node]; par[cur] != -1; cur = par[cur]) {
        int p = par[cur];
        int d = dist[node][--l]; // distance from 'node' to parent centroid 'p'
        DS[p].add(d, val);       // add node to p's full subtree
        DS_par[cur].add(d, val); // save the same entry to cancel 'cur's branch later
    }
}

ll query(int node, int k) {
    ll ans = DS[node].query(k); // nodes inside node's own centroid subtree
    for (int cur = node, l = lvl[node]; par[cur] != -1; cur = par[cur]) {
        int p = par[cur];
        int d = dist[node][--l]; // distance from 'node' to 'p'
        if (d <= k) {
            int rem = k - d;              // remaining distance allowed from 'p'
            ans += DS[p].query(rem);      // add all valid nodes in p's subtree
            ans -= DS_par[cur].query(rem); // remove overcounted nodes from cur's branch
        }
    }
    return ans;
}
    
--------------------------------------------------------------------
// another version

// to count all pahts that pass from each node



//    ->> practice makes perfect


#include<bits/stdc++.h>
using namespace std;
#define hi cerr<<"Hi\n";

/* ===================  NO CLEAN CODE HERE  =================== */

const int N = 2e5+5;
vector<int>gr[N];
string s;
int a[N] , sz[N];
long long  ans[N] ;
bool del[N];

void init_sz(int node , int p) {
    sz[node] = 0 ;
    if (del[node])
        return ;
    sz[node] = 1;
    for (auto ch:gr[node]) {
        if (ch != p) {
            init_sz(ch , node);
            sz[node] += sz[ch];
        }
    }
}

int centroid(int node , int p , int tot) {
    for (auto ch:gr[node])
        if (ch != p && !del[ch] && sz[ch] > tot / 2 )
            return centroid(ch , node , tot);
    return node;
}

int fr[1 << 20];

void dfs(int node , int p , int mask , int val) {
    fr[mask] += val;
    for (auto ch:gr[node])
        if (!del[ch] && ch != p)
            dfs(ch , node , mask ^ a[ch] , val);
}

long long solve(int node , int p , int mask) {
    long long rt = fr[mask];
    for (int i = 0 ; i < 20 ; i++)
        rt += fr[mask ^ (1 << i)];
    for (auto ch:gr[node])
        if (ch != p && !del[ch])
            rt += solve(ch , node , mask ^ a[ch]);
    ans[node] += rt;
    return rt;
}

void decomposition(int node ) {
    init_sz(node , -1);
    int cen = centroid(node , -1 , sz[node]);
    del[cen] = true;
    long long rt = 0 ;
    dfs(cen , -1 , a[cen] , 1);
    rt += fr[0];
    for (int i = 0; i < 20 ; i++)
        rt += fr[1 << i];
    for (auto ch:gr[cen]) {
        if (del[ch])continue;
        dfs(ch , cen , a[cen] ^ a[ch] , -1);
        rt += solve(ch , cen , a[ch]);
        dfs(ch , cen , a[cen] ^ a[ch] , 1);
    }
    dfs(cen , -1 , a[cen] , -1);
    ans[cen] += rt >> 1;
    for (auto ch:gr[cen])
        if (!del[ch])
            decomposition(ch);
}

void maybe() {

    int n ;cin >> n ;
    for (int i  =0 ; i < n - 1; i++) {
        int x,y;cin >> x >> y;
        gr[x].push_back(y);
        gr[y].push_back(x);
    }
    cin >> s;
    for (int i  = 0 ; i < n; i++)
        a[i + 1] = 1 << (s[i] - 'a');
    decomposition(1);
    for (int i =1;i<=n ; i++)
        cout << ans[i] + 1 << ' ';
    cout << '\n';

}


signed main() {

    ios::sync_with_stdio(0);cin.tie(0);
    int tc = 1;
    //cin>>tc;
    while(tc--)
        maybe();

}
