struct DynamicMEX {
    vector<vector<uint64_t>> g;
    vector<int> f;
    int n;

    DynamicMEX(int N) : n(N), f(N + 1) { // O(N)
        for (int sz = N + 1; ; ) {
            int b = (sz + 63) >> 6;
            g.emplace_back(b, ~0ULL);
            if (sz & 63) g.back().back() = (1ULL << (sz & 63)) - 1;
            if (b == 1) break;
            sz = b;
        }
    }

    void flip(int x) { // O(log_64 N)
        for (auto &v : g) {
            int b = x >> 6;
            bool was = v[b];
            v[b] ^= 1ULL << (x & 63);
            if (was == (bool)v[b]) break;
            x = b;
        }
    }

    void add(int x) { // O(log_64 N)
        if (x >= 0 && x <= n && !f[x]++) flip(x);
    }

    void remove(int x) { // O(log_64 N)
        if (x >= 0 && x <= n && f[x] && !--f[x]) flip(x);
    }

    int get() { // O(log_64 N)
        if (!g.back()[0]) return n + 1;
        int x = 0;
        for (int i = g.size() - 1; i >= 0; i--)
            x = (x << 6) + __builtin_ctzll(g[i][x]);
        return x;
    }
};
