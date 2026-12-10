#include <bits/stdc++.h>
using namespace std;

// Palindromic Tree (Eertree) - O(N) build, O(N * ALPHA) memory
// Node 0: even root (len = 0, link = 1)
// Node 1: odd root  (len = -1, link = 1)
// Real distinct palindromes are nodes 2 .. t.size() - 1
struct Eertree {
    static constexpr int ALPHA = 26;
    static constexpr char BASE = 'a';

    struct Node {
        int len = 0, link = 0;
        int diff = 0, slink = 0; // for O(N log N) palindrome DP
        int cnt = 0;             // frequency (call propagate() first)
        int num = 0;             // number of palindromic suffixes ending here
        int end_pos = 0;         // 1-indexed end position in s
        int nxt[ALPHA] = {};     // use map<int, int> if alphabet is large
    };

    string s;
    vector<Node> t;
    vector<int> end_node; // end_node[i] = longest pal suffix node at 1-indexed pos i
    int last;
    long long tot_pals;
    bool propagated;

    Eertree(int max_n = 0) {
        init(max_n);
    }

    Eertree(const string& str) {
        init((int)str.size());
        for (char ch : str) add(ch);
    }

    void init(int max_n) {
        s = "#";
        t.clear();
        t.reserve(max_n + 2);
        t.resize(2);
        t[0].len = 0;  t[0].link = 1;
        t[1].len = -1; t[1].link = 1;

        end_node.clear();
        end_node.reserve(max_n + 1);
        end_node.push_back(0); // dummy for 1-indexing

        last = 0;
        tot_pals = 0;
        propagated = false;
    }

    int get_link(int node) {
        int pos = (int)s.size() - 1;
        while (s[pos - t[node].len - 1] != s[pos]) {
            node = t[node].link;
        }
        return node;
    }

    // Adds one char; returns node of longest palindromic suffix
    int add(char ch) {
        s.push_back(ch);
        int c = ch - BASE;
        int cur = get_link(last);

        if (!t[cur].nxt[c]) {
            int node = (int)t.size();
            t.emplace_back();
            t[node].len = t[cur].len + 2;
            t[node].end_pos = (int)s.size() - 1;

            // Set link BEFORE setting t[cur].nxt[c] = node
            t[node].link = t[get_link(t[cur].link)].nxt[c];
            t[node].num = t[t[node].link].num + 1;

            // Series link for O(N log N) DP
            t[node].diff = t[node].len - t[t[node].link].len;
            if (t[node].diff == t[t[node].link].diff)
                t[node].slink = t[t[node].link].slink;
            else
                t[node].slink = t[node].link;

            t[cur].nxt[c] = node;
        }

        last = t[cur].nxt[c];
        t[last].cnt++;
        tot_pals += t[last].num;
        end_node.push_back(last);
        return last;
    }

    // Propagates exact frequencies down suffix links (safe to call multiple times)
    void propagate() {
        if (propagated) return;
        for (int i = (int)t.size() - 1; i >= 2; i--) {
            t[t[i].link].cnt += t[i].cnt;
        }
        propagated = true;
    }

    // --- Standard Applications ---

    // 1. Number of distinct non-empty palindromes - O(1)
    int distinct_count() const {
        return (int)t.size() - 2;
    }

    // 2. Total number of palindromic substrings (with duplicates) - O(1)
    long long total_count() const {
        return tot_pals;
    }

    // 3. Number of palindromes ending at 0-indexed position i - O(1)
    int count_ending_at(int i) const {
        return t[end_node[i + 1]].num;
    }

    // 4. Length of longest palindrome ending at 0-indexed position i - O(1)
    int longest_ending_at(int i) const {
        return t[end_node[i + 1]].len;
    }

    // 5. Longest palindromic substring as {0-indexed start, length} - O(N)
    pair<int, int> longest_pal() const {
        int best = 0;
        for (int i = 2; i < (int)t.size(); i++) {
            if (t[i].len > t[best].len) best = i;
        }
        return {t[best].end_pos - t[best].len, t[best].len};
    }

    // 6. Maximum value of (length * frequency) over all palindromes - O(N)
    long long max_len_times_freq() {
        propagate();
        long long ans = 0;
        for (int i = 2; i < (int)t.size(); i++) {
            ans = max(ans, 1LL * t[i].len * t[i].cnt);
        }
        return ans;
    }

    // 7. All distinct palindromes as {0-indexed start, length, frequency} - O(N)
    vector<array<int, 3>> get_all_palindromes() {
        propagate();
        vector<array<int, 3>> res;
        res.reserve(distinct_count());
        for (int i = 2; i < (int)t.size(); i++) {
            res.push_back({t[i].end_pos - t[i].len, t[i].len, t[i].cnt});
        }
        return res;
    }

    // 8. Minimum number of palindromes to partition the string - O(N log N)
    // (Replace min with + mod M and dp[0] = 1 to count partition ways)
    int min_palindrome_partition() const {
        int n = (int)s.size() - 1;
        const int INF = 1e9;
        vector<int> dp(n + 1, INF);
        vector<int> series_dp(t.size(), INF);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int v = end_node[i]; t[v].len > 0; v = t[v].slink) {
                series_dp[v] = dp[i - (t[t[v].slink].len + t[v].diff)];
                if (t[v].diff == t[t[v].link].diff) {
                    series_dp[v] = min(series_dp[v], series_dp[t[v].link]);
                }
                dp[i] = min(dp[i], series_dp[v] + 1);
            }
        }
        return dp[n];
    }
};
