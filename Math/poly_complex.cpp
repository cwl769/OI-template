// 复数域多项式：FFT 卷积、幂级数逆/log/exp/开方、
// 除法取模、三角/反三角函数、求导/积分/求值。
// 依赖 <complex> <vector> <algorithm> <cmath> <iostream>。
typedef std::complex<double> Complex;
const double PI = std::acos(-1.0);
void fft(std::vector<Complex>& a, bool inv) {
  int n = (int)a.size();
  for (int i = 1, j = 0; i < n; ++i) {
    int bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit; if (i < j) std::swap(a[i], a[j]);
  }
  for (int len = 1; len < n; len <<= 1) {
    double ang = PI / len * (inv ? 1 : -1);
    Complex wl(std::cos(ang), std::sin(ang));
    for (int i = 0; i < n; i += len << 1) {
      Complex w(1);
      for (int j = 0; j < len; ++j) {
        Complex u = a[i + j], t = w * a[i + j + len];
        a[i + j] = u + t; a[i + j + len] = u - t; w *= wl;
      }
    }
  }
  if (inv) for (Complex& x : a) x /= n;
}
std::vector<Complex> convolution(std::vector<Complex> a,
                                 std::vector<Complex> b) {
  if (a.empty() || b.empty()) return {};
  int need = (int)a.size() + (int)b.size() - 1, n = 1;
  while (n < need) n <<= 1;
  a.resize(n); b.resize(n); fft(a, false); fft(b, false);
  for (int i = 0; i < n; ++i) a[i] *= b[i];
  fft(a, true); a.resize(need); return a;
}
struct Poly {
  std::vector<Complex> v;
  Poly() {}
  Poly(const std::vector<Complex>& a) : v(a) {}
  Poly(std::vector<Complex>&& a) : v(std::move(a)) {}
  Poly(Complex c) : v{c} {}
  int size() const { return (int)v.size(); }
  bool empty() const { return v.empty(); }
  int deg() const { return size() - 1; }
  Poly& cut(int n) {
    if (n < 0) n = 0;
    v.resize(n); return *this;
  }
  Poly& trim(double eps = 1e-9) {
    while (!v.empty() && std::abs(v.back()) <= eps)
      v.pop_back();
    return *this;
  }
  Poly operator+(const Poly& b) const {
    Poly a; a.v.resize(std::max(size(), b.size()));
    for (int i = 0; i < size(); ++i) a.v[i] += v[i];
    for (int i = 0; i < b.size(); ++i) a.v[i] += b.v[i];
    return a;
  }
  Poly operator-(const Poly& b) const {
    Poly a; a.v.resize(std::max(size(), b.size()));
    for (int i = 0; i < size(); ++i) a.v[i] += v[i];
    for (int i = 0; i < b.size(); ++i) a.v[i] -= b.v[i];
    return a;
  }
  Poly operator-() const {
    Poly a = *this; for (Complex& x : a.v) x = -x;
    return a;
  }
  Poly operator*(const Poly& b) const {
    return Poly(convolution(v, b.v));
  }
  Poly operator*(Complex k) const {
    Poly a = *this; for (Complex& x : a.v) x *= k;
    return a;
  }
  Poly& operator+=(const Poly& b){return *this=*this+b;}
  Poly& operator-=(const Poly& b){return *this=*this-b;}
  Poly& operator*=(const Poly& b){return *this=*this*b;}
  Poly& operator*=(Complex k) { return *this = *this * k; }
  // f0: inv/sqrt!=0, log=1, exp/trig/invtrig=0
  Poly inv(int n) const {
    if (n <= 0) return Poly();
    Poly f(Complex(1) / v[0]);
    for (int m = 1; m < n; m <<= 1) {
      int len = m << 1;
      Poly a = *this; a.cut(len);
      Poly t = a * f; t.cut(len);
      Poly g = f * (Poly(2) - t); g.cut(len);
      f = std::move(g);
    }
    f.cut(n); return f;
  }
  Poly deriv() const {
    Poly a; if (size() > 1) a.v.resize(size() - 1);
    for (int i = 1; i < size(); ++i)
      a.v[i - 1] = v[i] * Complex(i);
    return a;
  }
  Poly integral() const {
    Poly a; a.v.resize(size() + 1);
    for (int i = 0; i < size(); ++i)
      a.v[i + 1] = v[i] / Complex(i + 1);
    return a;
  }
  Complex eval(Complex x) const {
    Complex a(0);
    for (int i = size() - 1; i >= 0; --i)
      a = a * x + v[i];
    return a;
  }
  Complex operator()(Complex x) const { return eval(x); }
  Poly log(int n) const {
    if (n <= 1) return Poly();
    Poly d = deriv(); d.cut(n - 1);
    Poly a = d * inv(n - 1); a.cut(n - 1);
    return a.integral();
  }
  Poly exp(int n) const {
    Poly f = *this; f.cut(n);
    Poly a(Complex(1));
    for (int m = 1; m < n; m <<= 1) {
      int len = m << 1;
      Poly t = a.log(len); t = f - t; t.v[0] += 1;
      a = a * t; a.cut(len);
    }
    a.cut(n); return a;
  }
  Poly sqrt(int n) const {
    if (n <= 0) return Poly();
    Poly f(std::sqrt(v[0])), h(Complex(0.5));
    for (int m = 1; m < n; m <<= 1) {
      int len = m << 1;
      Poly fi = f.inv(len);
      Poly a = *this; a.cut(len);
      Poly t = a * fi; t.cut(len);
      f = (f + t) * h; f.cut(len);
    }
    f.cut(n); return f;
  }
  Poly div(const Poly& b) const {
    Poly f = *this, g = b; f.trim(); g.trim();
    if (g.empty() || f.size() < g.size()) return Poly();
    int n = f.size() - 1, m = g.size() - 1, k = n - m + 1;
    Poly rf, rg;
    for (int i = n; i >= 0; --i) rf.v.push_back(f.v[i]);
    for (int i = m; i >= 0; --i) rg.v.push_back(g.v[i]);
    rf.cut(k); Poly qr = rf * rg.inv(k); qr.cut(k);
    Poly q;
    for (int i = k - 1; i >= 0; --i) q.v.push_back(qr.v[i]);
    return q;
  }
  Poly mod(const Poly& b) const {
    Poly g = b; g.trim();
    if (g.empty()) return Poly();
    Poly q = div(g);
    Poly r = *this - q * g;
    if (r.size() > g.size() - 1) r.cut(g.size() - 1);
    return r;
  }
  Poly sin(int n) const {
    Complex i(0, 1); Poly u = *this * i;
    Poly e1 = u.exp(n), e2 = (-u).exp(n);
    Complex w = Complex(1) / (Complex(2) * i);
    Poly a = (e1 - e2) * w; a.cut(n); return a;
  }
  Poly cos(int n) const {
    Complex i(0, 1); Poly u = *this * i;
    Poly e1 = u.exp(n), e2 = (-u).exp(n);
    Poly a = (e1 + e2) * Complex(0.5);
    a.cut(n); return a;
  }
  Poly tan(int n) const {
    Poly s = sin(n), c = cos(n);
    Poly a = s * c.inv(n); a.cut(n); return a;
  }
  Poly asin(int n) const {
    if (n <= 1) return Poly();
    Poly t = Poly(Complex(1)) - (*this) * (*this);
    t.cut(n);
    Poly q = t.sqrt(n).inv(n);
    Poly d = deriv(); d.cut(n - 1);
    Poly a = d * q; a.cut(n - 1);
    return a.integral();
  }
  Poly acos(int n) const { return -asin(n); }
  Poly atan(int n) const {
    if (n <= 1) return Poly();
    Poly t = Poly(Complex(1)) + (*this) * (*this);
    t.cut(n);
    Poly q = t.inv(n);
    Poly d = deriv(); d.cut(n - 1);
    Poly a = d * q; a.cut(n - 1);
    return a.integral();
  }
  friend std::ostream& operator<<(std::ostream& os,
                                  const Poly& p) {
    for (int i = 0; i < p.size(); ++i)
      os << (i ? " " : "") << p.v[i];
    return os << std::endl;
  }
};
