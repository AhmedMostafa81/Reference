#include <bits/stdc++.h>
using namespace std;

using T = int; // Change to long long and BITS = 60 for 64-bit values
const int MAXN = 200005;
const int BITS = 30;
const int SZ = MAXN * (BITS + 1) + 5;

struct PersistentTrie {
    struct Node {
        int ch[2], cnt;
    } tr[SZ];

    int ptr, root[MAXN];

    void init() {
        ptr = 0;
        tr[0] = {{0, 0}, 0};
        root[0] = 0;
    }

    int insert(int pre, T x) {
        int rt = ++ptr, u = rt;
        tr[u].cnt = tr[pre].cnt + 1;
        for (int i = BITS - 1; i >= 0; i--) {
            int b = (x >> i) & 1;
            tr[u].ch[b ^ 1] = tr[pre].ch[b ^ 1];
            tr[u].ch[b] = ++ptr;
            u = tr[u].ch[b];
            pre = tr[pre].ch[b];
            tr[u].cnt = tr[pre].cnt + 1;
        }
        return rt;
    }

    // Max (a[i] ^ x) for i in [L, R], pass l = root[L - 1], r = root[R]
    T max_xor(int l, int r, T x) {
        T res = 0;
        for (int i = BITS - 1; i >= 0; i--) {
            int b = (x >> i) & 1;
            int want = b ^ 1;
            if (tr[tr[r].ch[want]].cnt - tr[tr[l].ch[want]].cnt > 0) {
                res |= (T(1) << i);
                l = tr[l].ch[want];
                r = tr[r].ch[want];
            } else {
                l = tr[l].ch[b];
                r = tr[r].ch[b];
            }
        }
        return res;
    }

    // Count of i in [L, R] with (a[i] ^ x) <= k
    int count_le(int l, int r, T x, T k) {
        if (k < 0) return 0;
        if (k >= (T(1) << BITS) - 1) return tr[r].cnt - tr[l].cnt;
        int ans = 0;
        for (int i = BITS - 1; i >= 0; i--) {
            int b = (x >> i) & 1;
            int kb = (k >> i) & 1;
            if (kb) {
                ans += tr[tr[r].ch[b]].cnt - tr[tr[l].ch[b]].cnt;
                l = tr[l].ch[b ^ 1];
                r = tr[r].ch[b ^ 1];
            } else {
                l = tr[l].ch[b];
                r = tr[r].ch[b];
            }
        }
        return ans + tr[r].cnt - tr[l].cnt;
    }
} trie;




trie.init();
for (int i = 1; i <= n; i++) {
    T x;
    cin >> x;
    trie.root[i] = trie.insert(trie.root[i - 1], x);
}
// Query [L, R] (1-indexed):
// trie.max_xor(trie.root[L - 1], trie.root[R], x);
