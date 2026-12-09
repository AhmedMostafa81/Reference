Double Hashing for Unrooted Trees
Idea:

We calculate a hash representing the structure of the tree, independent of node labels.
1. Find the tree center(s).
2. If there is one center, root the tree at it.
3. If there are two centers, consider them children of a virtual root.
4. For each node, recursively calculate its children's hashes.
5. Sort the children hashes and combine them using Polynomial Hashing with two different MODs and BASEs.



### C++ Implementation

```cpp
using Hash = pair<int, int>;

const int MOD1 = 1e9 + 7;
const int MOD2 = 1e9 + 9;

int BASE1, BASE2;

void init_hash() {
    mt19937_64 rng(
        chrono::steady_clock::now().time_since_epoch().count()
    );

    BASE1 = uniform_int_distribution<int>(2, MOD1 - 2)(rng);
    BASE2 = uniform_int_distribution<int>(2, MOD2 - 2)(rng);
}

// Combines the hashes of all children.
Hash combine(vector<Hash> child_hashes) {
    sort(child_hashes.begin(), child_hashes.end());

    long long h1 = 1, h2 = 1;

    h1 = (h1 * BASE1 + child_hashes.size()) % MOD1;
    h2 = (h2 * BASE2 + child_hashes.size()) % MOD2;

    for (auto [x, y] : child_hashes) {
        h1 = (h1 * BASE1 + x + 1) % MOD1;
        h2 = (h2 * BASE2 + y + 1) % MOD2;
    }

    return {(int)h1, (int)h2};
}

// Calculates the hash of a rooted subtree.
Hash dfs(int u, int p, const vector<vector<int>>& g) {
    vector<Hash> child_hashes;

    for (int v : g[u]) {
        if (v == p) continue;

        child_hashes.push_back(dfs(v, u, g));
    }

    return combine(child_hashes);
}

// Calculates the hash of an unrooted tree.
Hash get_tree_hash(const vector<vector<int>>& g) {
    vector<int> c = get_centers(g);

    if (c.size() == 1)
        return dfs(c[0], -1, g);

    Hash x = dfs(c[0], c[1], g);
    Hash y = dfs(c[1], c[0], g);

    // Treat the two centers as children of a virtual root.
    return combine({x, y});
}
```

### Usage

```cpp
init_hash(); // Call ONCE before comparing trees.

Hash h1 = get_tree_hash(g1);
Hash h2 = get_tree_hash(g2);

bool isomorphic = (h1 == h2);
```

**Important:**
- Use the same BASEs for all trees being compared.
- Random BASEs reduce the probability of adversarial collisions.
- Double Hashing is probabilistic, not mathematically collision-free.
- The code assumes a non-empty, undirected tree and 0-indexed adjacency lists.

### Complexity

- Finding centers: \(O(N)\).
- DFS and hashing: \(O(N)\) excluding sorting.
- Sorting child hashes: \(O(N \log N)\) worst case.
- Total Time: \(O(N \log N)\).
- Space: \(O(N)\), including recursion stack.
