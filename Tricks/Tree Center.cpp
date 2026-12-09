
/*
    Tree Centers - Applications:

    - Tree Isomorphism:
      Root both trees at their centers to compare their structures.

    - Tree Hashing:
      Use the center(s) as roots to compute a canonical tree hash.

    - Minimize Tree Height:
      Rooting a tree at its center(s) gives the minimum possible height.

    - Tree Diameter:
      The center(s) lie at the middle of the tree's diameter.

    Note: A tree has either one or two centers.
*/

// Unweighted tree centers (1-indexed), O(n)
vector<int> get_centers() {
    vector<int> deg(n + 1), q;
    for (int i = 1; i <= n; ++i)
        if ((deg[i] = adj[i].size()) <= 1) q.push_back(i);

    int rem = n;
    while (rem > 2) {
        rem -= q.size();
        vector<int> nq;
        for (int u : q)
            for (int v : adj[u])
                if (--deg[v] == 1) nq.push_back(v);
        q.swap(nq);
    }
    return q;
}
