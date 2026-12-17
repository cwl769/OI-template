// 需外部 constexpr MOD（质数）；G 为原根，默认 3。
// f0: inv/sqrt!=0 (sqrt QR), log=1, exp/trig/invtrig=0
// trig: MOD % 4 == 1
constexpr int G = 3;
int qp(int a, i64 b) {
  int r = 1;
  for (; b; b >>= 1, a = 1LL * a * a % MOD)
    if (b & 1) r = 1LL * r * a % MOD;
  return r;
}
int sqrt_mod(int a) {
  a = (a % MOD + MOD) % MOD;
  if (!a) return 0;
  i64 q = MOD - 1; int s = 0;
  while (~q & 1) q >>= 1, ++s;
  int z = 2;
  while (qp(z, MOD >> 1) != MOD - 1) ++z;
  int c = qp(z, q), x = qp(a, (q + 1) >> 1);
  int t = qp(a, q), m = s;
  while (t != 1) {
    int i = 0, u = t;
    while (u != 1) u = 1LL * u * u % MOD, ++i;
    int b = qp(c, 1LL << (m - i - 1));
    x = 1LL * x * b % MOD;
    c = 1LL * b * b % MOD;
    t = 1LL * t * c % MOD;
    m = i;
  }
  return x;
}
void ntt(std::vector<int>& a, bool inv = false) {
  int n = a.size();
  for (int i = 1, j = 0; i < n; ++i) {
    int b = n >> 1;
    for (; j & b; b >>= 1) j ^= b;
    j ^= b;
    if (i < j) std::swap(a[i], a[j]);
  }
  static std::vector<int> r{0, 1};
  for (int k = (int)r.size(); k < n; k <<= 1) {
    int e = qp(G, (MOD - 1) / (k << 1));
    r.resize(2 * k);
    for (int i = k; i < 2 * k; ++i) {
      int j = i >> 1;
      r[i] = i & 1 ? 1LL * r[j] * e % MOD : r[j];
    }
  }
  for (int l = 1; l < n; l <<= 1)
    for (int i = 0; i < n; i += l << 1)
      for (int j = 0; j < l; ++j) {
        int u = a[i + j];
        int v = 1LL * a[i + j + l] * r[l + j] % MOD;
        a[i + j] = u + v < MOD ? u + v : u + v - MOD;
        a[i + j + l] = u < v ? u - v + MOD : u - v;
      }
  if (inv) {
    std::reverse(a.begin() + 1, a.end());
    int iv = qp(n, MOD - 2);
    for (int& x : a) x = 1LL * x * iv % MOD;
  }
}
std::vector<int> conv(std::vector<int> a,
                      std::vector<int> b) {
  int n = a.size(), m = b.size();
  if (!n || !m) return {};
  int d = n + m - 1;
  if (std::min(n, m) <= 60) {
    std::vector<int> c(d);
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < m; ++j)
        c[i + j] = (c[i + j] + 1LL * a[i] * b[j]) % MOD;
    return c;
  }
  int z = 1; while (z < d) z <<= 1;
  a.resize(z); b.resize(z);
  ntt(a); ntt(b);
  for (int i = 0; i < z; ++i)
    a[i] = 1LL * a[i] * b[i] % MOD;
  ntt(a, true);
  a.resize(d);
  return a;
}
struct PolyMod {
  std::vector<int> v;
  PolyMod() {}
  PolyMod(std::vector<int> a) : v(std::move(a)) {}
  PolyMod(i64 x) : v{(int)((x % MOD + MOD) % MOD)} {}
  int size() const { return (int)v.size(); }
  bool empty() const { return v.empty(); }
  int deg() const { return size() - 1; }
  bool isZero() const { return v.empty(); }
  PolyMod& cut(int n) { v.resize(n); return *this; }
  PolyMod& trim() {
    while (!v.empty() && !v.back()) v.pop_back();
    return *this;
  }
  PolyMod& operator+=(const PolyMod& b) {
    v.resize(std::max(size(), b.size()));
    for (int i = 0; i < b.size(); ++i)
      v[i] = (v[i] + b.v[i]) % MOD;
    return *this;
  }
  PolyMod& operator-=(const PolyMod& b) {
    v.resize(std::max(size(), b.size()));
    for (int i = 0; i < b.size(); ++i)
      v[i] = (v[i] - b.v[i] + MOD) % MOD;
    return *this;
  }
  PolyMod operator+(const PolyMod& b) const {
    PolyMod a = *this; a += b; return a;
  }
  PolyMod operator-(const PolyMod& b) const {
    PolyMod a = *this; a -= b; return a;
  }
  PolyMod operator-() const {
    PolyMod a = *this;
    for (int& x : a.v) if (x) x = MOD - x;
    return a;
  }
  PolyMod operator*(const PolyMod& b) const {
    return PolyMod(conv(v, b.v));
  }
  PolyMod operator*(i64 k) const {
    k = (k % MOD + MOD) % MOD;
    PolyMod a = *this;
    for (int& x : a.v) x = 1LL * x * k % MOD;
    return a;
  }
  PolyMod& operator*=(const PolyMod& b) {
    return *this = *this * b;
  }
  PolyMod& operator*=(i64 k) {
    k = (k % MOD + MOD) % MOD;
    for (int& x : v) x = 1LL * x * k % MOD;
    return *this;
  }
  bool operator==(const PolyMod& b) const{return v==b.v;}
  bool operator!=(const PolyMod& b) const{return v!=b.v;}
  PolyMod inv(int n) const {
    if (n <= 0) return {};
    PolyMod f(qp(v[0], MOD - 2));
    for (int m = 1; m < n; m <<= 1) {
      int l = m << 1;
      PolyMod a = *this; a.cut(l);
      PolyMod t = a * f; t.cut(l);
      f = f * (PolyMod(2) - t); f.cut(l);
    }
    f.cut(n); return f;
  }
  // 快速 inv（替换上面；需 nextpow2(n) 整除 MOD - 1）
  // PolyMod inv(int n) const {
  //   if (n <= 0) return {};
  //   PolyMod f(qp(v[0], MOD - 2));
  //   for (int m = 1; m < n; m <<= 1) {
  //     int l = m << 1;
  //     std::vector<int> a(l), b(l);
  //     for (int i = 0; i < std::min(size(), l); ++i)
  //       a[i] = v[i];
  //     for (int i = 0; i < m; ++i) b[i] = f.v[i];
  //     ntt(a); ntt(b);
  //     for (int i = 0; i < l; ++i)
  //       a[i] = 1LL * a[i] * b[i] % MOD;
  //     ntt(a, true);
  //     for (int i = 0; i < m; ++i) a[i] = !i;
  //     for (int i = m; i < l; ++i)
  //       a[i] = (MOD - a[i]) % MOD;
  //     ntt(a);
  //     for (int i = 0; i < l; ++i)
  //       a[i] = 1LL * a[i] * b[i] % MOD;
  //     ntt(a, true);
  //     f.v.resize(l);
  //     for (int i = m; i < l; ++i) f.v[i] = a[i];
  //   }
  //   f.cut(n); return f;
  // }
  PolyMod deriv() const {
    PolyMod a; if (size() > 1) a.v.resize(size() - 1);
    for (int i = 1; i < size(); ++i)
      a.v[i - 1] = 1LL * v[i] * i % MOD;
    return a;
  }
  PolyMod integral() const {
    int n = size(); PolyMod a; a.v.resize(n + 1);
    if (!n) return a;
    std::vector<int> iv(n + 1);
    iv[1] = 1;
    for (int i = 2; i <= n; ++i)
      iv[i] = 1LL * (MOD - MOD / i) * iv[MOD % i] % MOD;
    for (int i = 0; i < n; ++i)
      a.v[i + 1] = 1LL * v[i] * iv[i + 1] % MOD;
    return a;
  }
  PolyMod log(int n) const {
    if (n <= 1) return {};
    PolyMod d = deriv(); d.cut(n - 1);
    return (d * inv(n - 1)).cut(n - 1).integral();
  }
  PolyMod exp(int n) const {
    PolyMod f = *this; f.cut(n); PolyMod a(1);
    for (int m = 1; m < n; m <<= 1) {
      int l = m << 1;
      PolyMod t = a.log(l); t = f - t;
      t.v[0] = (t.v[0] + 1) % MOD;
      a = a * t; a.cut(l);
    }
    a.cut(n); return a;
  }
  int eval(i64 x) const {
    x = (x % MOD + MOD) % MOD;
    int r = 0;
    for (int i = size() - 1; i >= 0; --i)
      r = (1LL * r * x + v[i]) % MOD;
    return r;
  }
  int operator()(i64 x) const { return eval(x); }
  PolyMod sqrt(int n) const {
    if (n <= 0) return {};
    PolyMod f(sqrt_mod(v[0]));
    int h = (MOD + 1) / 2;
    for (int m = 1; m < n; m <<= 1) {
      int l = m << 1;
      PolyMod t = *this; t.cut(l);
      t = t * f.inv(l); t.cut(l);
      f = (f + t) * h; f.cut(l);
    }
    f.cut(n); return f;
  }
  PolyMod div(const PolyMod& b) const {
    PolyMod f = *this, g = b;
    f.trim(); g.trim();
    if (g.empty() || f.size() < g.size()) return {};
    int k = f.size() - g.size() + 1;
    PolyMod rf, rg;
    rf.v.assign(f.v.rbegin(), f.v.rend());
    rg.v.assign(g.v.rbegin(), g.v.rend());
    rf.cut(k); PolyMod q = rf * rg.inv(k); q.cut(k);
    std::reverse(q.v.begin(), q.v.end());
    return q;
  }
  PolyMod mod(const PolyMod& b) const {
    PolyMod g = b; g.trim();
    if (g.empty()) return {};
    PolyMod r = *this - div(g) * g;
    if (r.size() >= g.size()) r.cut(g.size() - 1);
    return r;
  }
  static int imag() { return qp(G, (MOD - 1) / 4); }
  PolyMod sin(int n) const {
    int i = imag();
    PolyMod u = *this * i, e = u.exp(n), f = (-u).exp(n);
    return ((e - f) * qp(2LL * i % MOD, MOD - 2)).cut(n);
  }
  PolyMod cos(int n) const {
    int i = imag();
    PolyMod u = *this * i, e = u.exp(n), f = (-u).exp(n);
    return ((e + f) * ((MOD + 1) / 2)).cut(n);
  }
  PolyMod tan(int n) const {
    return (sin(n) * cos(n).inv(n)).cut(n);
  }
  PolyMod asin(int n) const {
    if (n <= 1) return {};
    PolyMod t = PolyMod(1) - *this * *this; t.cut(n);
    PolyMod q = t.sqrt(n).inv(n);
    PolyMod d = deriv(); d.cut(n - 1);
    return (d * q).cut(n - 1).integral();
  }
  PolyMod acos(int n) const { return -asin(n); }
  PolyMod atan(int n) const {
    if (n <= 1) return {};
    PolyMod t = PolyMod(1) + *this * *this; t.cut(n);
    PolyMod q = t.inv(n);
    PolyMod d = deriv(); d.cut(n - 1);
    return (d * q).cut(n - 1).integral();
  }
  friend std::ostream& operator<<(std::ostream& o,
                                  const PolyMod& p) {
    for (int x : p.v) o << x << ' ';
    return o;
  }
};
