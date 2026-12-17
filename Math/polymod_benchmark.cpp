#include <iostream>
#include <vector>

typedef long long i64;
typedef std::vector<int> veci;
using std::cout;

#include "Math/poly_mod.cpp"

int main() {
    const int N = 1 << 20;
    for(int T = 4; T; --T) {
        std::vector<Mint<998244353> > a(N), b(N);
        for (int i = 0; i < N; ++i) a[i] = i + 1, b[i] = N - i;
        PolyMod<998244353, 3> pa(a), pb(b);
        auto pc = pa * pb;
        cout << pc.v[N-1] << std::endl;
    }
    return 0;
}