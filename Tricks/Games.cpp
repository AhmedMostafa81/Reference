#include <bits/stdc++.h>
using namespace std;

/*
 * 1. Moore's Nim-k
 * Problem: n piles. Each turn, pick 1..k piles and remove >= 1 stones from each.
 * Solution: Losing iff for every bit, (count of piles with bit set) % (k + 1) == 0.
 * Note: k = 1 is standard Nim (XOR == 0).
 */
bool moores_nim_wins(const vector<long long>& a, int k) {
    for (int b = 0; b < 62; b++) {
        int cnt = 0;
        for (long long x : a) cnt += (x >> b) & 1;
        if (cnt % (k + 1) != 0) return true;
    }
    return false;
}

/*
 * 1b. Bounded Nim (Subtraction Game)
 * Problem: n piles. Each turn, pick 1 pile and remove 1..k stones (or 1..k[i] per pile).
 * Solution: Grundy(x) = x % (k + 1). Winning iff XOR of all Grundy values != 0.
 */
bool bounded_nim_wins(const vector<long long>& a, long long k) {
    long long xr = 0;
    for (long long x : a) xr ^= x % (k + 1);
    return xr != 0;
}

/*
 * 2. Green Hackenbush (Tree)
 * Problem: Rooted tree (root = ground). Each turn, cut an edge; any part disconnected from root falls off.
 * Solution: sg[u] = XOR of (sg[v] + 1) for all children v of u. First wins iff sg[root] != 0.
 * Generalizations:
 *   - Multiple ground nodes: merge all of them into a single root.
 *   - General graph (Fusion Principle): contract any cycle into one node.
 *     Even cycle -> disappears (0). Odd cycle -> 1 self-loop (XORs 1 into sg).
 */
int hackenbush_dfs(int u, int p, const vector<vector<int>>& adj) {
    int sg = 0;
    for (int v : adj[u]) {
        if (v != p) sg ^= (hackenbush_dfs(v, u, adj) + 1);
    }
    return sg;
}

/*
 * 3. Fibonacci Nim
 * Problem: 1 pile of n stones. Move 1: take 1..(n - 1). Next moves: take 1..(2 * prev_move).
 * Solution: Losing iff n is a Fibonacci number (1, 2, 3, 5, 8, ...).
 * Winning move (Zeckendorf): write n as sum of non-consecutive Fibs (greedy).
 *   Take the smallest Fib in the sum. Mid-game with max take = limit: wins iff limit >= smallest_fib.
 */
bool fib_nim_wins(long long n) {
    long long a = 1, b = 1;
    while (b < n) {
        if (a > n - b) return true; // prevents overflow
        long long nxt = a + b;
        a = b;
        b = nxt;
    }
    return b != n;
}

/*
 * 4. Wythoff's Game
 * Problem: 2 piles (a, b). Take >= 1 from one pile, OR equal >= 1 from both.
 * Solution: Assume a <= b and k = b - a.
 *   Losing iff a == floor(k * phi), where phi = (1 + sqrt(5)) / 2.
 *   Exact check (no float precision issues up to 1e18):
 *   d = 2*a - k >= 0 and d^2 <= 5*k^2 < (d + 2)^2.
 */
bool wythoff_wins(long long a, long long b) {
    if (a > b) swap(a, b);
    long long k = b - a;
    // Fast version (safe for a, b <= 1e15 using long double):
    // return a != (long long)(k * ((1.0L + sqrtl(5.0L)) / 2.0L));

    // Exact version (safe up to 1e18):
    __int128 d = 2 * (__int128)a - k;
    if (d < 0) return true;
    __int128 fk2 = 5 * (__int128)k * k;
    return !(d * d <= fk2 && fk2 < (d + 2) * (d + 2));
}
