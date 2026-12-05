// query in log(n) * log(m)

template <typename T = long long>
struct LazyFenwick2D {
    int n, m;
    struct Node { T a, b, c, d; };
    vector<vector<Node>> bit;

    LazyFenwick2D(int n = 0, int m = 0) { init(n, m); }

    void init(int _n, int _m) {
        n = _n;
        m = _m;
        bit.assign(n + 1, vector<Node>(m + 1, {0, 0, 0, 0}));
    }

    void _add(int x, int y, T v) {
        T vx = v * (x - 1), vy = v * (y - 1), vxy = vx * (y - 1);
        for (int i = x; i <= n; i += i & -i)
            for (int j = y; j <= m; j += j & -j) {
                auto& t = bit[i][j];
                t.a += v;
                t.b += vx;
                t.c += vy;
                t.d += vxy;
            }
    }

    void add(int x1, int y1, int x2, int y2, T v) {
        x1 = max(x1, 1); y1 = max(y1, 1);
        x2 = min(x2, n); y2 = min(y2, m);
        if (x1 > x2 || y1 > y2) return;
        _add(x1, y1, v);
        _add(x1, y2 + 1, -v);
        _add(x2 + 1, y1, -v);
        _add(x2 + 1, y2 + 1, v);
    }

    T pref(int x, int y) const {
        x = min(x, n); y = min(y, m);
        T sa = 0, sb = 0, sc = 0, sd = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j) {
                const auto& t = bit[i][j];
                sa += t.a;
                sb += t.b;
                sc += t.c;
                sd += t.d;
            }
        return sa * x * y - sb * y - sc * x + sd;
    }

    T query(int x1, int y1, int x2, int y2) const {
        x1 = max(x1, 1); y1 = max(y1, 1);
        x2 = min(x2, n); y2 = min(y2, m);
        if (x1 > x2 || y1 > y2) return 0;
        return pref(x2, y2) - pref(x1 - 1, y2)
             - pref(x2, y1 - 1) + pref(x1 - 1, y1 - 1);
    }
};
