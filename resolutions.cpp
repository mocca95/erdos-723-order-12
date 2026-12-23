// Iteratively remove partitions that cannot occur at a given block.
// Input: number of blocks and partitions, then their masks as lists of indices.
#ifdef NDEBUG
#error Enable assertions
#endif
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace std;

using Mask = __uint128_t;
inline Mask bit(int i) {
    assert(i >= 0 && i < 128);
    return Mask(1) << i;
}
inline int first(Mask x) {
    assert(x);
    return uint64_t(x) ? __builtin_ctzll(uint64_t(x))
                       : 64 + __builtin_ctzll(uint64_t(x >> 64));
}
struct Row { Mask mask; int id; };
vector<Row> rows[14];
vector<char> used;
int chosen[13], goal, remaining;
bool found;

// The rows at each depth are the partitions still disjoint on the
// blocks other than the fixed one. Visit a pivot of small frequency.
void search(Mask need, int n, int depth) {
    if (!need) {
        assert(depth == goal);
        found = true;
        for (int q = 0; q < depth; q++) {
            if (!used[chosen[q]]) --remaining;
            used[chosen[q]] = true;
        }
        return;
    }
    if (!n || depth == goal) return;
    Row *cur = rows[depth].data(), *next = rows[depth+1].data();
    Mask seen = 0, repeated = 0;
    for (int i = 0; i < n; ++i) {
        repeated |= seen & cur[i].mask;
        seen |= cur[i].mask;
    }
    if (seen != need) return;
    int pivot;
    if (seen != repeated) pivot = first(seen ^ repeated);
    else {
        int count[128] = {};
        for (int i = 0; i < n; ++i)
            for (Mask t = cur[i].mask; t; t &= t-1) ++count[first(t)];
        pivot = first(need);
        for (Mask t = need; t; t &= t-1)
            if (count[first(t)] < count[pivot]) pivot = first(t);
    }
    for (int i = 0; i < n; ++i) if (cur[i].mask & bit(pivot)) {
        int k = 0;
        for (int j = 0; j < n; ++j) {
            next[k] = cur[j];
            k += !(cur[j].mask & cur[i].mask);
        }
        chosen[depth] = cur[i].id;
        search(need ^ cur[i].mask, k, depth+1);
        if (!remaining) return; // all input rows already witnessed
    }
}
int read_int() {
    int t;
    cin >> t;
    assert(cin && t >= 0);
    return t;
}
int main() {
    int N = read_int(), V = read_int();
    vector<uint64_t> blocks(N, 0);
    vector<vector<int>> parts(V), at(N);
    for (auto& mask : blocks) {
        int k = read_int();
        assert(k >= 2 && k <= 4);
        for (int j = 0; j < k; ++j) {
            int p = read_int();
            assert(p < 64);
            mask |= uint64_t(1) << p;
        }
        assert(__builtin_popcountll(mask) == k);
    }
    for (int j = 0; j < V; ++j) {
        int k = read_int();
        while (k--) {
            int p = read_int();
            assert(p < N);
            parts[j].push_back(p);
            at[p].push_back(j);
        }
    }
    vector<char> keep(V, true);
    used.resize(V);
    bool changed;
    do {
        changed = false;
        for (int i = N-1; i >= 0; --i) {
            // Compress only the indices of blocks disjoint from i.
            vector<Mask> key(N, 0);
            int k = 0;
            Mask need = 0;
            for (int j = 0; j < N; ++j) if (!(blocks[i] & blocks[j])) {
                key[j] = bit(k++);
                need |= key[j];
            }
            rows[0].clear();
            for (int j : at[i]) if (keep[j]) {
                Mask mask = 0;
                for (int b : parts[j]) if (b != i) {
                    assert(key[b]);
                    mask |= key[b];
                }
                rows[0].push_back({mask, j});
                used[j] = false;
            }
            goal = 13 - __builtin_popcountll(blocks[i]);
            remaining = int(rows[0].size());
            for (int d = 1; d <= goal; ++d) rows[d].resize(remaining);
            found = false;
            search(need, remaining, 0);
            if (!found) {
                cout << "empty " << i << '\n';
                return 0;
            }
            for (auto row : rows[0]) if (!used[row.id]) {
                keep[row.id] = false;
                changed = true;
            }
        }
    } while (changed);
    cout << "stable";
    for (int j = 0; j < V; ++j) if (keep[j]) cout << ' ' << j;
    cout << '\n';
}
