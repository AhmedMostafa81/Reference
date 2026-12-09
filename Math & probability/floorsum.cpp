// Computes:
//   sum of floor((a * i + b) / c) for i in [0, n]
//
// Complexity: O(log(max(|a|, |c|)))
// Supports:   any integers a, b, c (c != 0), including negative values; returns 0 if n < 0.
//
// Useful tricks:
//   - Range [l, r]:       floor_sum(a, a * l + b, c, r - l)
//   - Ceiling sum (c>0):  floor_sum(a, b + c - 1, c, n)
//   - Large inputs (>1e9): change res and m to __int128 to prevent overflow.

using ll = long long;
ll fdiv(ll x, ll y) { return x / y - (x % y < 0); } // floor(x / y), requires y > 0

ll floor_sum(ll a, ll b, ll c, ll n) {
  if (n < 0) return 0;
  if (c < 0) a = -a, b = -b, c = -c;
  ll res = 0, s = 1;
  while (true) {
    ll qa = fdiv(a, c), qb = fdiv(b, c);
    a -= qa * c, b -= qb * c;
    res += s * (n * (n + 1) / 2 * qa + (n + 1) * qb);
    ll m = (a * n + b) / c;
    if (!m) break;
    res += s * m * n;
    s = -s;
    tie(a, b, c, n) = tuple(c, c - b - 1, a, m - 1);
  }
  return res;
}

// ============================================================

// Computes {f, g, h} modulo MOD for i in [0, n], where y(i) = floor((a * i + b) / c):
//   f -> sum of y(i)          for i in [0, n]
//   g -> sum of i * y(i)      for i in [0, n]
//   h -> sum of (y(i))^2      for i in [0, n]
//
// Complexity: O(log(max(|a|, |c|)))
// Supports:   any integers a, b, c (c != 0) and n up to 1e18; returns {0, 0, 0} if n < 0.
//
// Useful tricks:
//   - Range [l, r]:      call {f, g, h} = query(a, a * l + b, c, r - l)
//                        then f and h are ready, and true g = (g + l % MOD * f) % MOD
//   - Ceiling sum (c>0): replace b with b + c - 1
//   - Note on inv3:      (MOD + 1) / 3 works whenever MOD % 3 == 2 (true for 1e9+7 and 998244353).

using ll = long long;
using A = array<ll, 3>; // {f, g, h}
const ll MOD = 1e9 + 7, inv2 = (MOD + 1) / 2, inv3 = (MOD + 1) / 3;

ll fdiv(ll x, ll y) { return x / y - (x % y < 0); } // floor(x / y), requires y > 0

A query(ll a, ll b, ll c, ll n) {
  if (n < 0) return {0, 0, 0};
  if (c < 0) a = -a, b = -b, c = -c;
  ll qa = fdiv(a, c), qb = fdiv(b, c);
  a -= qa * c, b -= qb * c;
  qa = (qa % MOD + MOD) % MOD;
  qb = (qb % MOD + MOD) % MOD;

  ll nm = n % MOD, n1 = (n + 1) % MOD;
  ll s1 = nm * n1 % MOD * inv2 % MOD;                 // sum of i   for i in [0, n]
  ll s2 = s1 * (2 * nm + 1) % MOD * inv3 % MOD;       // sum of i^2 for i in [0, n]

  ll m = ((__int128)a * n + b) / c;
  A r = {0, 0, 0};
  if (m) {
    auto [f, g, h] = query(c, c - b - 1, a, m - 1);
    ll mm = m % MOD;
    r[0] = ((mm * nm - f) % MOD + MOD) % MOD;
    r[1] = ((mm * nm % MOD * n1 - h - f) % MOD + MOD) % MOD * inv2 % MOD;
    r[2] = ((nm * mm % MOD * mm - 2 * g - f) % MOD + MOD) % MOD;
  }

  ll f = (r[0] + qa * s1 + qb * n1) % MOD;
  ll g = (r[1] + qa * s2 + qb * s1) % MOD;
  ll h = (r[2] + 2 * qb % MOD * r[0] + 2 * qa % MOD * r[1]) % MOD;
  h = (h + qa * qa % MOD * s2 + qb * qb % MOD * n1 + 2 * qa * qb % MOD * s1) % MOD;
  return {f, g, h};
}

