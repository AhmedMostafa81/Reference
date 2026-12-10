// very important note : if you want to concatenate two strings use this s = s1 + "*" + s2; 
// not "#" or "$"


//   n * log^2

vector<int>suffix_array(string &tmp){
    string s = tmp + "$";
    int n = s.size();
    vector<int>p(n) , c(n); // order , class
    {
        // k = 0
        vector<pair<int, int>> a(n);
        for (int i = 0; i < n; i++)a[i] = {s[i], i};
        sort(a.begin(), a.end());
        for (int i = 0; i < n; i++)p[i] = a[i].second;
        c[p[0]] = 0;
        for (int i = 1; i < n; i++) {
            if (a[i].first == a[i - 1].first)
                c[p[i]] = c[p[i - 1]];
            else
                c[p[i]] = c[p[i - 1]] + 1;
        }
    }

    int k = 0;
    while((1 << k) < n){
        // k -> k + 1
        vector<pair<pair<int,int>,int>>a(n);
        for(int i =0;i<n;i++)
            a[i] = {{c[i], c[(i + (1 << k)) % n]} , i};
        sort(a.begin(), a.end());
        for (int i = 0; i < n; i++)p[i] = a[i].second;
        c[p[0]] = 0;
        for (int i = 1; i < n; i++) {
            if (a[i].first == a[i - 1].first)
                c[p[i]] = c[p[i - 1]];
            else
                c[p[i]] = c[p[i - 1]] + 1;
        }
        k++;
    }
    return p;
}
/////////////////////////////////////////////////////////////////////////////////////////
//   fast suffix array
//   n * log

void count_sort(vector<int>&p , vector<int>&c){
    int n = p.size();
    vector<int>cnt(n);
    for (auto &x : c)
        cnt[x]++;
    vector<int>p_new(n);
    vector<int>pos(n);
    pos[0] = 0;
    for (int i =1;i<n;i++)
        pos[i] = pos[i-1] + cnt[i-1];
    for (auto &x:p){
        int i = c[x];
        p_new[pos[i]] = x;
        pos[i]++;
    }
    p = p_new;
}

vector<int>suffix_array(string &tmp){
    string s = tmp + "$";
    int n = s.size();
    vector<int>p(n) , c(n); // order , class
    {
        // k = 0
        vector<pair<int, int>> a(n);
        for (int i = 0; i < n; i++)a[i] = {s[i], i};
        sort(a.begin(), a.end());
        for (int i = 0; i < n; i++)p[i] = a[i].second;
        c[p[0]] = 0;
        for (int i = 1; i < n; i++) {
            if (a[i].first == a[i - 1].first)
                c[p[i]] = c[p[i - 1]];
            else
                c[p[i]] = c[p[i - 1]] + 1;
        }
    }

    int k = 0;
    while((1 << k) < n){
        // k -> k + 1
        for (int i = 0; i < n ;i++)
            p[i] = (p[i] - (1 << k) + n) % n;
        count_sort(p,c);
        vector<int> c_new(n);
        c_new[p[0]] = 0;
        for(int i =1;i<n;i++){
            pair<int,int>prv = {c[p[i-1]],c[(p[i-1]+(1<<k)) % n]};
            pair<int,int>now = {c[p[i]],c[(p[i]+(1<<k)) % n]};
            if (now == prv)
                c_new[p[i]] = c_new[p[i-1]];
            else
                c_new[p[i]] = c_new[p[i-1]] + 1;
        }
        c = c_new;
        k++;
    }
    return p;
}

// to build LCP (longest common prefix)

    lcp = vector<int>(n);
    k = 0;
    for (int i = 0 ; i < n -1 ; i++){
        int pi = c[i];
        int j = p[pi-1];
        // lcp[i] = lcp(s[i..] , s[j..])
        while(s[i+k] == s[j+k])k++;
        lcp[pi] = k;
        k = max(0ll , k-1);
    }
-------------------------------------------------------------------------
    // ============================================================
// 1. Find SA range [L, R] of suffixes starting with pattern t
//    Returns {-1, -1} if not found | O(|t| log n)
// ============================================================
pair<int, int> find_range(const string &s, const vector<int> &p, const string &t) {
    int L = lower_bound(p.begin(), p.end(), t, [&](int i, const string &x) {
        return s.compare(i, x.size(), x) < 0;
    }) - p.begin();
    int R = upper_bound(p.begin(), p.end(), t, [&](const string &x, int i) {
        return s.compare(i, x.size(), x) > 0;
    }) - p.begin() - 1;
    return L <= R ? make_pair(L, R) : make_pair(-1, -1);
}
// ============================================================
// 6. LCP of suffixes s[i..] and s[j..] | O(1)
// ============================================================
template <class F>
int lcp_query(int i, int j, const vector<int> &c, const F &rmq) {
    if (i == j) return (int)c.size() - 1 - i;
    int l = c[i], r = c[j];
    if (l > r) swap(l, r);
    return rmq(l + 1, r);
}

// ============================================================
// 7. Find SA range [L, R] for substring s[idx .. idx + len - 1]
//    O(log n)
// ============================================================
template <class F>
pair<int, int> find_range_sub(int idx, int len, const vector<int> &c, const F &rmq) {
    int n = c.size(), pos = c[idx], L = pos, R = pos;
    int l = 1, r = pos - 1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (rmq(mid + 1, pos) >= len) L = mid, r = mid - 1;
        else l = mid + 1;
    }
    l = pos + 1, r = n - 1;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (rmq(pos + 1, mid) >= len) R = mid, l = mid + 1;
        else r = mid - 1;
    }
    return {L, R};
}
// ============================================================
// 8. Compare two 0-indexed substrings [l1, r1] and [l2, r2]
//    Returns -1 if first < second, 0 if equal, 1 if first > second | O(1)
// ============================================================
template <class F>
int cmp_sub(int l1, int r1, int l2, int r2, const vector<int> &c, const F &rmq) {
    int len1 = r1 - l1 + 1, len2 = r2 - l2 + 1;
    int common = (l1 == l2) ? (int)c.size() - 1 - l1
                            : rmq(min(c[l1], c[l2]) + 1, max(c[l1], c[l2]));
    if (common >= min(len1, len2)) return (len1 > len2) - (len1 < len2);
    return c[l1] < c[l2] ? -1 : 1;
}
// ============================================================
// 9. Longest common substring of two strings a and b | O(n)
//    Build SA & LCP on: comb = a + "#" + b + "$" (separator '#' > '$')
//    Pass len1 = a.size()
// ============================================================
string longest_common_sub(const string &comb, int len1, const vector<int> &p, const vector<int> &lcp) {
    int n = p.size(), best = 0, idx = 0;
    for (int i = 1; i < n; i++) {
        if ((p[i - 1] < len1) != (p[i] < len1) && lcp[i] > best) {
            best = lcp[i];
            idx = p[i];
        }
    }
    return comb.substr(idx, best);
}
---------------------------------------------------------------------------
    // get Kth subarray or how many subarrays equal
    struct SP { // sparse table

    int n , lg;
    vector<vector<int>>t;
    vector<int>log;
    int merge(int a,int b){return min(a , b) ; }

    SP(vector<int>&a) {
        n = a.size();
        log.assign(n+1 , 0);
        for (int i  = 2 ; i <= n ; i++)
            log[i] = log[i/2] + 1;
        lg = log[n] + 1;
        t.assign(lg , vector<int>(n));

        for (int i  = 0; i < n ; i++)
            t[0][i] = a[i];
        for (int j = 1;  j < lg ; j++)
            for (int i  = 0; i + (1 << j) <= n ;i++)
                t[j][i] = merge(t[j-1][i] , t[j-1][i + (1 << (j-1))]);
    }

    int get(int l,  int r) {
        int j = log[r-l+1];
        return merge(t[j][l] , t[j][r - (1 << j) + 1]);
    }

    int get_first_less_than(int idx , int val) {
        int s = idx , e = n-1 , mid , rt = n;
        while (s <= e) {
            mid = (s + e) >> 1;
            if (get(idx , mid) < val)
                rt = mid , e = mid - 1;
            else
                s = mid + 1;
        }
        return rt;
    }

};

void maybe() {

    string s;cin>>s;
    int n = s.size();
    int k ; cin >> k;
    if (k > 1ll * n *(n + 1) / 2)
        return void(cout << "No such line.\n");
    vector<int>lcp , sa;
    sa = suffix_adday(s , lcp);

    SP table(lcp);

    int cur = 0 ;
    for (int i = 1 ; i < lcp.size() ; i++) {
        int from = sa[i];
        for (int to = sa[i] + lcp[i] ; to < n ; to++) {
            int sz = to - from + 1;
            int cnt = table.get_first_less_than(i + 1 , sz) - i ;
            if (cur + cnt >= k) {
                cout << s.substr(from , sz) << '\n';
                return ;
            }
            cur += cnt;
        }
    }

}
