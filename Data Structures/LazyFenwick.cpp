#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct LazyFenwick {
    int n;
    // bit1 maintains the difference array
    // bit2 maintains the multiples to adjust the prefix sums
    vector<T> bit1, bit2;

    LazyFenwick(int _n) : n(_n) {
        bit1.assign(n + 1, 0);
        bit2.assign(n + 1, 0);
    }

    // Internal point update
    void _add(vector<T>& bit, int idx, T val) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += val;
    }

    // Internal prefix query
    T _query(vector<T>& bit, int idx) {
        T sum = 0;
        for (; idx > 0; idx -= idx & -idx) sum += bit[idx];
        return sum;
    }

    // RANGE ADD: Add 'val' to all elements in range [L, R]
    void add(int L, int R, T val) {
        if (L > R) return;
        _add(bit1, L, val);
        _add(bit1, R + 1, -val);
        _add(bit2, L, val * (L - 1));
        _add(bit2, R + 1, -val * R);
    }

    // RANGE AP ADD: Add a, a+d, a+2d, ... to [L, R]
    // Use query(idx) to get the exact point value at idx.
    void add_ap(int L, int R, T a, T d) {
        if (L > R) return;
        add(L, L, a);
        add(L + 1, R, d);
        add(R + 1, R + 1, -(a + d * (R - L)));
    }

    // PREFIX SUM: Get the sum of elements in range [1, idx]
    T query(int idx) {
        return _query(bit1, idx) * idx - _query(bit2, idx);
    }

    // RANGE SUM: Get the sum of elements in range [L, R]
    T query(int L, int R) {
        if (L > R) return 0;
        return query(R) - query(L - 1);
    }

    // POINT QUERY: Get the exact value at a single index
    T point_query(int idx) {
        return query(idx, idx);
    }

    // SET VALUE: Overwrite the value at an index
    void set_value(int idx, T target_val) {
        T current_val = point_query(idx);
        add(idx, idx, target_val - current_val);
    }

    // K-TH ELEMENT: Smallest idx in [1, n] with prefix sum >= k (O(log n))
    // Requires all array elements >= 0. Returns n + 1 if total sum < k.
    int kth(T k) {
        if (k <= 0) return 1;
        int pos = 0, step = 1;
        while ((step << 1) <= n) step <<= 1;
        T s1 = 0, s2 = 0;
        for (; step > 0; step >>= 1) {
            int nxt = pos + step;
            if (nxt <= n) {
                T ns1 = s1 + bit1[nxt];
                T ns2 = s2 + bit2[nxt];
                if (ns1 * nxt - ns2 < k) {
                    pos = nxt;
                    s1 = ns1;
                    s2 = ns2;
                }
            }
        }
        return pos + 1;
    }
};
