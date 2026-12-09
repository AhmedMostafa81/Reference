#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5; // max(n, m) + 5

int U[N], V[N], p[N], sz[N], comps;
vector<int> st;

int find_set(int v) {
    while (v != p[v]) v = p[v];
    return v;
}

void add(int idx) {
    int a = find_set(U[idx]), b = find_set(V[idx]);
    if (a == b) return;
    if (sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    st.push_back(b);
    comps--;
}

void rollback(int snap) {
    while ((int)st.size() > snap) {
        int b = st.back(); st.pop_back();
        sz[p[b]] -= sz[b];
        p[b] = b;
        comps++;
    }
}

void pewpew() {
    int n, m;
    if (!(cin >> n >> m)) return;
    for (int i = 0; i < m; i++) cin >> U[i] >> V[i];

    int q; cin >> q;
    int sq = max(1, (int)(m / sqrt(max(1, q))));
    vector<array<int, 4>> mo(q);
    for (int i = 0; i < q; i++) {
        int l, r; cin >> l >> r;
        --l, --r;
        mo[i] = {l / sq, r, l, i};
    }
    sort(mo.begin(), mo.end());

    iota(p, p + n + 1, 0);
    fill(sz, sz + n + 1, 1);
    comps = n;
    st.clear();

    vector<int> ans(q);
    int cur_b = -1, R = -1;

    for (auto &[b, r, l, idx] : mo) {
        int base = (b + 1) * sq;
        if (b != cur_b) {
            rollback(0);
            cur_b = b;
            R = base - 1;
        }
        if (r < base) {
            for (int i = l; i <= r; i++) add(i);
            ans[idx] = comps;
            rollback(0);
            continue;
        }
        while (R < r) add(++R);
        int snap = st.size();
        for (int i = base - 1; i >= l; i--) add(i);
        ans[idx] = comps;
        rollback(snap);
    }

    for (int x : ans) cout << x << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    pewpew();
}
