#include <bits/stdc++.h>
using namespace std;

using T = int; // Change to long long if needed

struct MergeSortTree {
    int n;
    vector<vector<T>> t;

    MergeSortTree() : n(0) {}
    MergeSortTree(const vector<T>& a) : n(a.size()), t(4 * n) {
        if (n > 0) build(1, 0, n - 1, a);
    }

    void build(int u, int l, int r, const vector<T>& a) {
        if (l == r) {
            t[u] = {a[l]};
            return;
        }
        int mid = (l + r) >> 1;
        build(u << 1, l, mid, a);
        build(u << 1 | 1, mid + 1, r, a);
        auto &L = t[u << 1], &R = t[u << 1 | 1];
        t[u].resize(L.size() + R.size());
        merge(L.begin(), L.end(), R.begin(), R.end(), t[u].begin());
    }

    int count_lt(int u, int l, int r, int ql, int qr, T x) const {
        if (ql <= l && r <= qr)
            return lower_bound(t[u].begin(), t[u].end(), x) - t[u].begin();
        int mid = (l + r) >> 1, res = 0;
        if (ql <= mid) res += count_lt(u << 1, l, mid, ql, qr, x);
        if (qr > mid) res += count_lt(u << 1 | 1, mid + 1, r, ql, qr, x);
        return res;
    }

    // Count of elements < x in [l, r] (0-indexed, inclusive)
    int count_lt(int l, int r, T x) const {
        return (l > r) ? 0 : count_lt(1, 0, n - 1, l, r, x);
    }

    // Count of elements with value in [lo, hi] within [l, r]
    int count_range(int l, int r, T lo, T hi) const {
        if (l > r || lo > hi) return 0;
        int right = (hi == numeric_limits<T>::max()) ? (r - l + 1) : count_lt(l, r, hi + 1);
        return right - count_lt(l, r, lo);
    }
};
