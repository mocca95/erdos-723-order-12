// Exclude a projective ternary code of dimension 5 and length 35
// whose nonzero weights belong to {18,24,27,30,33}.
#ifdef NDEBUG
#error Enable assertions
#endif
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
using namespace std;
using Mask = __uint128_t;
using Vec = array<int,5>;
vector<Vec> points;
Mask active[121], basis;
struct Counts { long long total, length, axes, feasible; } counts;

int weight(Mask x) {
    return __builtin_popcountll(uint64_t(x)) + __builtin_popcountll(uint64_t(x>>64));
}
int zeros(Vec x) { return count(x.begin(), x.end(), 0); }

void extend(Mask s, int start, int left, int odd) {
    if (left) {
        for (int i = start; i <= 121-left; ++i)
            extend(s ^ active[i], i+1, left-1, odd);
        return;
    }
    ++counts.total;
    if (weight(s) != 35) return;
    ++counts.length;
    for (int i = 0; i < 5; ++i) {
        int w = weight(s & active[i]);
        if (w != 27 && !(w == 33 && odd == 7)) return;
    }
    ++counts.axes;
    for (Mask a : active) {
        int w = weight(s & a);
        if (w < 18 || w == 21 || w%3) return;
    }
    ++counts.feasible;
}

int main() {
    // All nonzero vectors normalized to first nonzero entry one.
    for (int i = 0; i < 243; ++i) {
        Vec x;
        int a = i, h = 0;
        for (int &v : x) { v = a%3; a /= 3; if (!h && v) h = v; }
        if (h == 1) points.push_back(x);
    }
    sort(points.begin(), points.end(), [](Vec x, Vec y) {
        return zeros(x) != zeros(y) ? zeros(x) > zeros(y) : x < y;
    });
    assert(points.size() == 121);
    for (int i = 0; i < 121; ++i) {
        for (int j = 0; j < 121; ++j) {
            int c = 0;
            for (int k = 0; k < 5; ++k) c += points[i][k]*points[j][k];
            if (c%3) active[i] |= Mask(1)<<j;
        }
        assert(weight(active[i]) == 81);
        if (i < 5) basis ^= active[i];
    }
    for (int odd : {7, 11}) {
        counts = {};
        for (int h = 2; h <= 5; ++h) {
            // The sixth form has minimum support outside the chosen basis.
            // A monomial change makes it first in its weight group.
            int j = 5;
            while (zeros(points[j]) != 5-h) ++j;
            extend(basis ^ active[j], j+1, odd-6, odd);
        }
        printf("odd %d total %lld length %lld axes %lld feasible %lld\n",
               odd, counts.total, counts.length, counts.axes, counts.feasible);
        assert(!counts.feasible);
    }
}
