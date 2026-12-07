
/*
 * Time: O(N^(5/3)) with B = N^(2/3)  [moves: Q*B + (N/B)^2 * U]
 * With log in add/rem: O(N^(5/3) * log N), B stays N^(2/3) (both L/R & T pay log).
 * With O(K) per query answer: + O(Q*K), B stays N^(2/3).
 * Unbalanced N, Q, U (or move costs C_lr, C_t): B = cbrt(N^2 * U * C_t / (Q * C_lr))
 */



// {l/B, r/B, t, l, r, idx}
vector<tuple<int, int, int, int, int, int>> mo;
vector<pair<int, int>> upds; // {pos, val}
int a[N], L, R, T;

void add(int idx) {
    // add a[idx]
}

void rem(int idx) {
    // remove a[idx]
}

void apply(int u) {
    auto &[pos, val] = upds[u];
    if (L <= pos && pos <= R) rem(pos);
    swap(a[pos], val);
    if (L <= pos && pos <= R) add(pos);
}

void pewpew() {
    mo.clear();
    upds.clear();
    L = 0, R = -1, T = 0;

    int n, q;
    cin >> n >> q;
    int B = max(1, (int)pow(n, 2.0 / 3.0)); // optimal block size: N^(2/3)

    for (int i = 0; i < n; i++) cin >> a[i];

    int q_cnt = 0;
    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;
        if (type == 1) { // Query: [l, r]
            int l, r;
            cin >> l >> r;
            l--, r--;
            mo.pb({l / B, r / B, (int)upds.size(), l, r, q_cnt++});
        } else { // Update: a[pos] = val
            int pos, val;
            cin >> pos >> val;
            pos--;
            upds.pb({pos, val});
        }
    }

    vector<int> ans(q_cnt);
    sort(all(mo));

    for (auto &[bl, br, t, l, r, idx] : mo) {
        while (L > l) add(--L);
        while (R < r) add(++R);
        while (L < l) rem(L++);
        while (R > r) rem(R--);
        while (T < t) apply(T++);
        while (T > t) apply(--T);

        ans[idx] = /* current answer */;
    }

    for (int i = 0; i < q_cnt; i++)
        cout << ans[i] << '\n';
}
