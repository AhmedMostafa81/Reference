//    ->> practice makes perfect


#include<bits/stdc++.h>
using namespace std;

/* ===================  NO CLEAN CODE HERE  =================== */

struct SAM {
    struct state {
        map<char,int>nxt;
        int len , link;
        // long long cnt = 0 ;
    };
    vector<state>st;
    int sz , last;
    SAM(string &s) {
        int n = s.size();
        st.resize(2 * n + 1);

        st[0].link = -1;
        st[0].len = 0 ;
        sz = 1;
        last = 0;

        for (auto c:s)
            insert(c);

        // calc_cnt();
    }

    void insert(char  c) {
        int cur = sz++;

        // st[cur].cnt = 1;

        st[cur].len = st[last].len + 1;
        int p = last;
        while (p != -1 && st[p].nxt.count(c) == 0) {
            st[p].nxt[c] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;
        }
        else {
            int q = st[p].nxt[c];

            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            }
            else {
                int clone = sz++;
                st[clone].len = st[p].len + 1;
                st[clone].nxt = st[q].nxt;
                st[clone].link = st[q].link;

                while (p != -1 && st[p].nxt[c] == q) {
                    st[p].nxt[c] = clone;
                    p = st[p].link;
                }

                st[q].link = st[cur].link = clone;
            }
        }

        last = cur;
    }

    // void calc_cnt() { // n * log
    //     vector<pair<int,int>>v;
    //     for (int i = 1 ; i < sz ; i++)
    //         v.push_back({st[i].len , i});
    //     sort(v.rbegin() , v.rend());
    //     for (auto [_,node]:v)
    //         st[st[node].link].cnt += st[node].cnt;
    // }
    //
    // void calc_cnt(int n) {
    //     // O(n) counting sort by len
    //     vector<int> bucket(n + 1, 0), order(sz);
    //     for (int i = 0; i < sz; i++) bucket[st[i].len]++;
    //     for (int i = 1; i <= n; i++) bucket[i] += bucket[i - 1];
    //     for (int i = 0; i < sz; i++) order[--bucket[st[i].len]] = i;
    //
    //     // Propagate from longest len to shortest
    //     for (int i = sz - 1; i > 0; i--) {
    //         int node = order[i];
    //         st[st[node].link].cnt += st[node].cnt;
    //     }
    // }


    long long dis() { // distinct substrings
        long long rt = 0 ;

        for (int i = 1; i < sz ; i++)
            rt += st[i].len - st[st[i].link].len;

        return rt;
    }

};

void maybe() {
 // LCS between s and t
    string s , t;cin >> s >> t;

    SAM sam(s);
    int ans = 0 , cur_node = 0 , len = 0 ;
    for (int i = 0; i < t.size(); i++) {
        while (cur_node != -1 && !sam.st[cur_node].nxt.count(t[i])) {
            cur_node = sam.st[cur_node].link;
            // In short: forward edges can overshoot your match length,
            // while suffix links always trim your match down to an exact,
            // already-matched suffix.
            if (cur_node != -1)
                len = sam.st[cur_node].len;
        }
        if (cur_node == -1) {
            cur_node = 0;
            len = 0 ;
        }
        else {
            cur_node = sam.st[cur_node].nxt[t[i]];
            len++;
            ans = max(ans , len);
        }
    }
    cout << ans << '\n';

}


signed main() {

    ios::sync_with_stdio(0);cin.tie(0);
    int tc = 1;
    // cin>>tc;
    while(tc--)
        maybe();

}





//  Lexicographically K-th substring

struct state {
    map<char, int> nxt;
    int len, link;
    long long dp = 0; // number of distinct/non-distinct substrings starting from this state
};

// distinct
void calc_dp() {
    vector<pair<int, int>> v;
    for (int i = 0; i < sz; i++)
        v.push_back({st[i].len, i});
    sort(v.rbegin(), v.rend());

    for (auto [_, node] : v) {
        st[node].dp = (node == 0 ? 0 : 1);
        for (auto &[c, ch] : st[node].nxt)
            st[node].dp += st[ch].dp;
    }
}
string kth(long long k) { // 1-indexed
    if (!st[0].dp) calc_dp();
    if (k > st[0].dp) return ""; // out of bounds (total is n*(n+1)/2)
    
    string res;
    int node = 0;
    while (k > 0) {
        for (auto &[c, ch] : st[node].nxt) {
            if (k <= st[ch].dp) {
                res += c;
                node = ch;
                k--; // account for the substring ending at ch itself
                break;
            }
            k -= st[ch].dp;
        }
    }
    return res;
}

// non distinct
void calc_dp() { // you must call calc_cnt first
    vector<pair<int, int>> v;
    for (int i = 0; i < sz; i++)
        v.push_back({st[i].len, i});
    sort(v.rbegin(), v.rend());

    for (auto [_, node] : v) {
        st[node].dp = (node == 0 ? 0 : st[node].cnt);
        for (auto &[c, ch] : st[node].nxt)
            st[node].dp += st[ch].dp;
    }
}

string kth(long long k) { // 1-indexed
    if (!st[0].dp) calc_dp();
    if (k > st[0].dp) return ""; // out of bounds (total is n*(n+1)/2)

    string res;
    int node = 0;
    while (k > 0) {
        for (auto &[c, ch] : st[node].nxt) {
            if (k <= st[ch].dp) {
                res += c;
                node = ch;
                k -= st[ch].cnt; // subtract all occurrences of this substring
                break;
            }
            k -= st[ch].dp;
        }
    }
    return res;
}
