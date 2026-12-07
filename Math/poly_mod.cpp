// 模质数域多项式：NTT 卷积、幂级数逆/log/exp/开方。
// 除法取模、三角/反三角函数。
// 依赖 i64 与 <vector> <algorithm> <iostream>。
// MOD 须为质数，g 须为原根，NTT 长度须整除 MOD - 1。
// 积分/log/exp 要求长度 < MOD；三角要求 MOD % 4 == 1。
template <i64 MOD> struct Mint {
  static_assert(MOD > 1 && MOD <= 2147483647, "bad MOD");
  static constexpr int P = (int)MOD;
  int v;
  Mint() : v(0) {}
  Mint(i64 x) {
    x %= MOD; v = (int)(x < 0 ? x + MOD : x);
  }
  int val() const { return v; }
  Mint operator+(const Mint& b) const {
    int s = v + b.v; if (s >= P) s -= P;
    Mint a; a.v = s; return a;
  }
  Mint operator-(const Mint& b) const {
    int s = v - b.v; if (s < 0) s += P;
    Mint a; a.v = s; return a;
  }
  Mint operator*(const Mint& b) const {
    Mint a; a.v = (int)(1LL * v * b.v % MOD); return a;
  }
  Mint operator-() const {
    Mint a; a.v = v ? P - v : 0; return a;
  }
  Mint& operator+=(const Mint& b) {
    v += b.v; if (v >= P) v -= P; return *this;
  }
  Mint& operator-=(const Mint& b) {
    v -= b.v; if (v < 0) v += P; return *this;
  }
  Mint& operator*=(const Mint& b) {
    v = (int)(1LL * v * b.v % MOD); return *this;
  }
  Mint pow(i64 b) const {
    Mint a(1), r = *this;
    unsigned long long e = (unsigned long long)b;
    if (b < 0) { r = r.inv(); e = ~e + 1; }
    for (; e; e >>= 1) { if (e & 1) a *= r; r *= r; }
    return a;
  }
  Mint operator^(i64 b) const { return pow(b); }
  Mint inv() const { return pow(MOD - 2); }
  bool operator==(const Mint& b) const { return v == b.v; }
  bool operator!=(const Mint& b) const { return v != b.v; }
  friend std::ostream& operator<<(std::ostream& os,
                                  const Mint& x) {
    return os << x.v;
  }
};
template <i64 MOD> Mint<MOD> sqrt_mod(Mint<MOD> a) {
  if (a.val() == 0 || MOD == 2) return a;
  if (MOD % 4 == 3) return a.pow((MOD + 1) / 4);
  i64 q = MOD - 1; int s = 0;
  while ((q & 1) == 0) { q >>= 1; ++s; }
  Mint<MOD> z(2);
  while (z.pow((MOD - 1) / 2) != Mint<MOD>(MOD - 1))
    z += Mint<MOD>(1);
  Mint<MOD> c = z.pow(q), x = a.pow((q + 1) / 2);
  Mint<MOD> t = a.pow(q); int m = s;
  while (t != Mint<MOD>(1)) {
    int i = 0; Mint<MOD> tt = t;
    while (tt != Mint<MOD>(1)) { tt *= tt; ++i; }
    Mint<MOD> b = c.pow(1LL << (m - i - 1));
    x *= b; c = b * b; t *= c; m = i;
  }
  return x;
}
template <i64 MOD, i64 g>
void ntt(std::vector<Mint<MOD>>& a, bool inv) {
  int n = (int)a.size();
  for (int i = 1, j = 0; i < n; ++i) {
    int bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit; if (i < j) std::swap(a[i], a[j]);
  }
  for (int len = 1; len < n; len <<= 1) {
    auto wl = Mint<MOD>(g).pow((MOD - 1) / (len << 1));
    if (inv) wl = wl.inv();
    for (int i = 0; i < n; i += len << 1) {
      Mint<MOD> w(1);
      for (int j = i; j < i + len; ++j) {
        Mint<MOD> u = a[j], t = w * a[j + len];
        a[j] = u + t; a[j + len] = u - t; w *= wl;
      }
    }
  }
  if (inv) {
    Mint<MOD> ni = Mint<MOD>(n).inv();
    for (Mint<MOD>& x : a) x *= ni;
  }
}
template <i64 MOD, i64 g>
std::vector<Mint<MOD>> convolution(
  std::vector<Mint<MOD>> a, std::vector<Mint<MOD>> b) {
  if (a.empty() || b.empty()) return {};
  int need = (int)a.size() + (int)b.size() - 1;
  if ((int)std::min(a.size(), b.size()) <= 60) {
    std::vector<Mint<MOD>> c(need);
    for (int i = 0; i < (int)a.size(); ++i)
      for (int j = 0; j < (int)b.size(); ++j)
        c[i + j] += a[i] * b[j];
    return c;
  }
  int n = 1;
  while (n < need) n <<= 1;
  a.resize(n); b.resize(n);
  ntt<MOD, g>(a, false); ntt<MOD, g>(b, false);
  for (int i = 0; i < n; ++i) a[i] *= b[i];
  ntt<MOD, g>(a, true); a.resize(need); return a;
}
template <i64 MOD, i64 g> struct PolyMod {
  std::vector<Mint<MOD>> v;
  PolyMod() {}
  PolyMod(const std::vector<Mint<MOD>>& a) : v(a) {}
  PolyMod(std::vector<Mint<MOD>>&& a) : v(std::move(a)) {}
  PolyMod(Mint<MOD> x) : v{x} {}
  PolyMod(i64 x) : v{Mint<MOD>(x)} {}
  int size() const { return (int)v.size(); }
  bool empty() const { return v.empty(); }
  int deg() const { return size() - 1; }
  PolyMod& cut(int n) {
    if (n < 0) n = 0;
    v.resize(n); return *this;
  }
  PolyMod& trim() {
    while (!v.empty() && v.back().val() == 0) v.pop_back();
    return *this;
  }
  bool isZero() const { return v.empty(); }
  PolyMod operator+(const PolyMod& b) const {
    PolyMod a = *this;
    a.v.resize(std::max(size(), b.size()));
    for (int i = 0; i < b.size(); ++i) a.v[i] += b.v[i];
    return a;
  }
  PolyMod operator-(const PolyMod& b) const {
    PolyMod a = *this;
    a.v.resize(std::max(size(), b.size()));
    for (int i = 0; i < b.size(); ++i) a.v[i] -= b.v[i];
    return a;
  }
  PolyMod operator-() const {
    PolyMod a = *this; for (Mint<MOD>& x : a.v) x = -x;
    return a;
  }
  PolyMod operator*(const PolyMod& b) const {
    return PolyMod(convolution<MOD, g>(v, b.v));
  }
  PolyMod operator*(Mint<MOD> k) const {
    PolyMod a = *this; for (Mint<MOD>& x : a.v) x *= k;
    return a;
  }
  PolyMod operator*(i64 k) const{return *this*Mint<MOD>(k);}
  PolyMod& operator+=(const PolyMod& b) {
    return *this = *this + b;
  }
  PolyMod& operator-=(const PolyMod& b) {
    return *this = *this - b;
  }
  PolyMod& operator*=(const PolyMod& b) {
    return *this = *this * b;
  }
  PolyMod& operator*=(Mint<MOD> k) {
    return *this = *this * k;
  }
  PolyMod& operator*=(i64 k) { return *this = *this * k; }
  bool operator==(const PolyMod& b) const{return v==b.v;}
  bool operator!=(const PolyMod& b) const{return v!=b.v;}
  // f0: inv/sqrt!=0 (sqrt 需 QR), log=1, exp/trig=0
  PolyMod inv(int n) const {
    if (n <= 0) return PolyMod();
    PolyMod f(v[0].inv());
    for (int m = 1; m < n; m <<= 1) {
      int len = m << 1;
      PolyMod a = *this; a.cut(len);
      PolyMod t = a * f; t.cut(len);
      PolyMod nf = f * (PolyMod(2) - t); nf.cut(len);
      f = std::move(nf);
    }
    f.cut(n); return f;
  }
  PolyMod deriv() const {
    PolyMod a; if (size() > 1) a.v.resize(size() - 1);
    for (int i = 1; i < size(); ++i) a.v[i - 1] = v[i] * i;
    return a;
  }
  PolyMod integral() const {
    int n = size(); PolyMod a; a.v.resize(n + 1);
    if (n == 0) return a;
    std::vector<Mint<MOD>> inv(n + 1);
    inv[1] = 1;
    for (int i = 2; i <= n; ++i)
      inv[i] = Mint<MOD>(MOD - MOD / i) * inv[MOD % i];
    for (int i = 0; i < n; ++i)
      a.v[i + 1] = v[i] * inv[i + 1];
    return a;
  }
  PolyMod log(int n) const {
    if (n <= 1) return PolyMod();
    PolyMod d = deriv(); d.cut(n - 1);
    PolyMod a = d * inv(n - 1); a.cut(n - 1);
    return a.integral();
  }
  PolyMod exp(int n) const {
    PolyMod f = *this; f.cut(n);
    PolyMod a(1);
    for (int m = 1; m < n; m <<= 1) {
      int len = m << 1;
      PolyMod t = a.log(len); t = f - t; t.v[0] += 1;
      a = a * t; a.cut(len);
    }
    a.cut(n); return a;
  }
  Mint<MOD> eval(Mint<MOD> x) const {
    Mint<MOD> a(0);
    for (int i = size() - 1; i >= 0; --i)
      a = a * x + v[i];
    return a;
  }
  Mint<MOD> operator()(Mint<MOD> x) const{return eval(x);}
  PolyMod sqrt(int n) const {
    if (n <= 0) return PolyMod();
    PolyMod f(sqrt_mod<MOD>(v[0]));
    Mint<MOD> h = Mint<MOD>(2).inv();
    for (int m = 1; m < n; m <<= 1) {
      int len = m << 1;
      PolyMod fi = f.inv(len);
      PolyMod a = *this; a.cut(len);
      PolyMod t = a * fi; t.cut(len);
      f = (f + t) * h; f.cut(len);
    }
    f.cut(n); return f;
  }
  PolyMod div(const PolyMod& b) const {
    PolyMod f = *this, h = b; f.trim(); h.trim();
    if (h.empty() || f.size() < h.size()) return PolyMod();
    int n = f.size() - 1, m = h.size() - 1, k = n - m + 1;
    PolyMod rf, rg;
    for (int i = n; i >= 0; --i) rf.v.push_back(f.v[i]);
    for (int i = m; i >= 0; --i) rg.v.push_back(h.v[i]);
    rf.cut(k); PolyMod qr = rf * rg.inv(k); qr.cut(k);
    PolyMod q;
    for (int i = k - 1; i >= 0; --i) q.v.push_back(qr.v[i]);
    return q;
  }
  PolyMod mod(const PolyMod& b) const {
    PolyMod h = b; h.trim();
    if (h.empty()) return PolyMod();
    PolyMod q = div(h);
    PolyMod r = *this - q * h;
    if (r.size() > h.size() - 1) r.cut(h.size() - 1);
    return r;
  }
  static Mint<MOD> imag() {
    return Mint<MOD>(g).pow((MOD - 1) / 4);
  }
  PolyMod sin(int n) const {
    static_assert(MOD % 4 == 1, "sin: MOD % 4 == 1");
    PolyMod u = *this * imag();
    PolyMod e1 = u.exp(n), e2 = (-u).exp(n);
    Mint<MOD> w = (imag() * Mint<MOD>(2)).inv();
    PolyMod a = (e1 - e2) * w; a.cut(n); return a;
  }
  PolyMod cos(int n) const {
    static_assert(MOD % 4 == 1, "cos: MOD % 4 == 1");
    PolyMod u = *this * imag();
    PolyMod e1 = u.exp(n), e2 = (-u).exp(n);
    PolyMod a = (e1 + e2) * Mint<MOD>(2).inv();
    a.cut(n); return a;
  }
  PolyMod tan(int n) const {
    PolyMod s = sin(n), c = cos(n);
    PolyMod a = s * c.inv(n); a.cut(n); return a;
  }
  PolyMod asin(int n) const {
    if (n <= 1) return PolyMod();
    PolyMod t = PolyMod(1) - (*this) * (*this);
    t.cut(n);
    PolyMod q = t.sqrt(n).inv(n);
    PolyMod d = deriv(); d.cut(n - 1);
    PolyMod a = d * q; a.cut(n - 1);
    return a.integral();
  }
  PolyMod acos(int n) const { return -asin(n); }
  PolyMod atan(int n) const {
    if (n <= 1) return PolyMod();
    PolyMod t = PolyMod(1) + (*this) * (*this);
    t.cut(n);
    PolyMod q = t.inv(n);
    PolyMod d = deriv(); d.cut(n - 1);
    PolyMod a = d * q; a.cut(n - 1);
    return a.integral();
  }
  friend std::ostream& operator<<(std::ostream& os,
                                  const PolyMod& p) {
    for (int i = 0; i < p.size(); ++i)
      os << (i ? " " : "") << p.v[i].val();
    return os << std::endl;
  }
};
