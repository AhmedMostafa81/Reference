#include <bits/stdc++.h>
using namespace std;

// Fast Segmented Sieve (mod 30 wheel), works up to N = 2e9
vector<int> sieve(int N, int Q = 17, int L = 1 << 15) {
    if (N < 2) return {};
    static const int rs[] = {1, 7, 11, 13, 17, 19, 23, 29};
    struct P { int p, pos[8]; };

    int v = sqrt(N);
    vector<char> isp(v + 1, 1);
    for (int i = 2; i * i <= v; ++i)
        if (isp[i])
            for (int j = i * i; j <= v; j += i) isp[j] = 0;

    vector<int> primes;
    primes.reserve(N > 100 ? N / (log(N) - 1.1) : 30);
    for (int x : {2, 3, 5}) primes.push_back(x);

    vector<P> sp;
    int pbeg = 0, prod = 1;
    for (int p = 7; p <= v; ++p) {
        if (!isp[p]) continue;
        if (p <= Q) { prod *= p; ++pbeg; primes.push_back(p); }
        P pp{p, {}};
        for (int t = 0; t < 8; ++t) {
            long long j = (p <= Q) ? p : 1LL * p * p;
            while (j % 30 != rs[t]) j += 2 * p;
            pp.pos[t] = j / 30;
        }
        sp.push_back(pp);
    }

    vector<uint8_t> pre(prod, 0xFF);
    for (int pi = 0; pi < pbeg; ++pi)
        for (int t = 0; t < 8; ++t)
            for (int i = sp[pi].pos[t]; i < prod; i += sp[pi].p)
                pre[i] &= ~(1 << t);

    int bsz = (L + prod - 1) / prod * prod;
    vector<uint8_t> blk(bsz);
    int M = (N + 29LL) / 30;

    for (int beg = 0; beg < M; beg += bsz) {
        int end = min(M, beg + bsz), len = end - beg;

        for (int i = 0; i < len; i += prod)
            memcpy(&blk[i], pre.data(), prod);
        if (beg == 0) blk[0] &= 0xFE;

        for (int pi = pbeg; pi < (int)sp.size(); ++pi) {
            auto& pp = sp[pi];
            if (1LL * pp.p * pp.p >= 1LL * end * 30) break;
            for (int t = 0; t < 8; ++t) {
                int i = pp.pos[t] - beg;
                uint8_t m = ~(1 << t);
                for (; i < len; i += pp.p) blk[i] &= m;
                pp.pos[t] = beg + i;
            }
        }

        for (int i = 0; i < len; ++i)
            for (int m = blk[i]; m; m &= m - 1)
                primes.push_back((beg + i) * 30 + rs[__builtin_ctz(m)]);
    }

    while (!primes.empty() && primes.back() > N) primes.pop_back();
    return primes;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto p = sieve(100000000);
    cout << "Count: " << p.size() << "\n";
    if (!p.empty()) cout << "Last prime: " << p.back() << "\n";
}
