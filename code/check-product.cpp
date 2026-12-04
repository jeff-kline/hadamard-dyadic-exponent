// Exact periodic power spectra of zero-padded integer sign sequences.
// Du and Jiang's equations (35) and (37), specialized to binary inputs.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using Seq = std::vector<int>;
using Quad = std::array<Seq, 4>;
using Pair = std::array<Seq, 2>;
constexpr int prime = 998244353, primitive_root = 3;

int product(int a, int b) { return int(int64_t(a) * b % prime); }
int power(int a, int n) {
    int result = 1;
    while (n) {
        if (n % 2) result = product(result, a);
        a = product(a, a);
        n /= 2;
    }
    return result;
}
void transform(Seq& a) {
    const int n = int(a.size());
    for (int i = 1, j = 0; i < n; ++i) {
        int k = n >> 1;
        while (j & k) { j ^= k; k >>= 1; }
        j ^= k;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int width = 2; width <= n; width *= 2) {
        const int step = power(primitive_root, (prime-1)/width);
        for (int i = 0; i < n; i += width) {
            int w = 1;
            for (int j = 0; j < width/2; ++j) {
                const int u = a[i+j], v = product(w, a[i+j+width/2]);
                a[i+j] = (u+v) % prime;
                a[i+j+width/2] = (u-v+prime) % prime;
                w = product(w, step);
            }
        }
    }
}
bool complementary(const Quad& quad) {
    const int s = int(quad[0].size());
    int n = 1;
    while (n < 2*s) n *= 2;
    assert((prime-1)%n == 0 && 4*s < prime);
    assert(power(primitive_root, (prime-1)/2) == prime-1);
    Seq sum(n);
    for (const Seq& sequence : quad) {
        assert(int(sequence.size()) == s);
        Seq spectrum(n);
        for (int i = 0; i < s; ++i) {
            assert(sequence[i] == 1 || sequence[i] == -1);
            spectrum[i] = sequence[i] == 1 ? 1 : prime-1;
        }
        transform(spectrum);
        for (int i = 0; i < n; ++i)
            sum[i] = (sum[i] + product(spectrum[i], spectrum[(n-i)%n])) % prime;
    }
    return std::all_of(sum.begin(), sum.end(), [s](int x) { return x == 4*s; });
}
Pair twice(const Pair& in) {
    Pair out{in[0], in[0]};
    for (int x : in[1]) { out[0].push_back(x); out[1].push_back(-x); }
    return out;
}
Quad sparse(const Quad& q) {
    const int a = int(q[0].size()), c = int(q[2].size()), n = 2*(a+c);
    Quad out{Seq(n), Seq(n), Seq(n), Seq(n)};
    for (int i = 0; i < a; ++i) {
        out[0][i] = q[0][i]; out[0][n-a+i] = q[1][i];
        out[2][i] = q[1][a-i-1]; out[2][n-a+i] = -q[0][a-i-1];
    }
    for (int i = 0; i < c; ++i) {
        out[1][a+i] = q[2][i]; out[1][a+c+i] = q[3][i];
        out[3][a+i] = q[3][c-i-1]; out[3][a+c+i] = -q[2][c-i-1];
    }
    return out;
}
Quad compose(const Quad& host, const Pair& a, const Pair& g) {
    const Quad x=sparse(host), y=sparse({a[0],a[1],g[0],g[1]});
    const int m=int(x[0].size()), n=int(y[0].size());
    Quad z{Seq(m*n),Seq(m*n),Seq(m*n),Seq(m*n)};
    for (int i=0;i<m;++i) for (int j=0;j<n;++j) {
        const int k=i*n+j, r=m-1-i, t=n-1-j;
        z[0][k]= x[0][i]*y[1][t]-x[2][r]*y[0][j]+x[1][i]*y[2][j]+x[3][i]*y[3][j];
        z[1][k]= x[0][r]*y[0][j]+x[2][i]*y[1][t]-x[1][i]*y[3][t]+x[3][i]*y[2][t];
        z[2][k]= x[1][r]*y[0][j]-x[3][i]*y[1][j]+x[0][i]*y[3][t]+x[2][i]*y[2][j];
        z[3][k]=-x[1][i]*y[1][j]-x[3][r]*y[0][j]+x[0][i]*y[2][t]-x[2][i]*y[3][j];
    }
    return z;
}
int main() {
    const Pair one{Seq{1},Seq{1}};
    const Pair four=twice(twice(one)), eight=twice(four);
    const Pair ten{Seq{1,-1,-1,1,-1,1,-1,-1,-1,1},Seq{1,-1,-1,-1,-1,-1,-1,1,1,-1}};
    Quad q{Seq{1},Seq{1},Seq{1},Seq{1}};
    const auto checkStep = [&](const Pair& a, const Pair& g) {
        const auto expected=8*q[0].size()*(a[0].size()+g[0].size());
        q=compose(q,a,g);
        assert(q[0].size()==expected && complementary(q));
        // Check that the first two outputs fail to be a Golay pair.
        assert(!complementary({q[0],q[1],q[0],q[1]}));
        std::cout << "Exact complementary binary quadruple at length " << expected << "\n";
    };
    checkStep(eight,ten); checkStep(four,one); checkStep(one,twice(ten));
    q[0][5] *= -1;
    assert(!complementary(q));
    std::cout << "One-sign negative control detected.\n";
}
