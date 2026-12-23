#ifdef NDEBUG
#error Assertions required
#endif
// Exhaustive search for six subplanes in a degree-four maximal arc of order 12.
// Build with c++ -std=c++17 -O3 planes723.cpp -o planes723
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using Mask = std::uint64_t;
constexpr int n = 40, pairs = 780, lines = 130;
constexpr Mask all = (Mask(1)<<n) - 1;
Mask bit(int i) { return Mask(1)<<i; }
int size(Mask m) { return __builtin_popcountll(m); }
int first(Mask m) { assert(m); return __builtin_ctzll(m); }

struct Row {
    Mask points = 0, separates = 0;
    std::array<int,6> cols{};
    bool available = true;
};

struct Case {
    int membership[n]{}, at[n][n]{};
    Mask planes[6]{}, pairmask[pairs]{}, chosen[lines]{};
    std::vector<std::pair<int,int>> twins;
    std::vector<Row> rows;
    std::vector<int> through[pairs];
    int degree[pairs]{};
    std::uint64_t count=0, pencil=0, gap=0, left=0;

    // The fourfold memberships omit d pairwise disjoint pairs, fixed in order.
    explicit Case(int d) {
        int mult[64]{}, total=0;
        for (int i=0;i<d;++i) mult[63 ^ (3 << (2*i))] = 1;
        for (int k=3;k>=0;--k)
            for (int s=0;s<64;++s) if (size(s)==k) {
                const int target[] = {40,13,4,1};
                mult[s]=target[k];
                for(int t=0;t<64;++t) if(t!=s && (s&t)==s) mult[s]-=mult[t];
                assert(mult[s]>=0);
            }
        for (int s=63;s>=0;--s)
            for(int j=0;j<mult[s];++j) {
                assert(total<n);
                membership[total]=s;
                for(int i=0;i<6;++i) if(s&bit(i)) planes[i]|=bit(total);
                ++total;
            }
        assert(total==n);
        int p=0;
        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) {
            if(membership[i]==membership[j]) twins.emplace_back(i,j);
            pairmask[p]=bit(i)|bit(j);
            at[i][j]=p++;
        }
        assert(twins.size()<64 && p==pairs);
        for(int a=0;a<n;++a) for(int b=a+1;b<n;++b)
        for(int c=b+1;c<n;++c) for(int e=c+1;e<n;++e) {
            Row r;
            r.points=bit(a)|bit(b)|bit(c)|bit(e);
            bool ok=true;
            for(Mask plane:planes) {
                int k=size(plane&r.points);
                if(k!=1 && k!=4) ok=false;
            }
            if(!ok) continue;
            for(int i=0;i<(int)twins.size();++i) {
                auto [u,v]=twins[i];
                if (bool(r.points&bit(u))!=bool(r.points&bit(v))) r.separates|=bit(i);
            }
            r.cols={at[a][b],at[a][c],at[a][e],at[b][c],at[b][e],at[c][e]};
            for(int col:r.cols) {
                through[col].push_back(rows.size());
                ++degree[col];
            }
            rows.push_back(r);
        }
    }

    // Is some selected pair of planes on a pencil of four?
    bool forbidden() const {
        for(int i=0;i<6;++i) for(int j=0;j<i;++j) {
            Mask axis=planes[i]&planes[j], rest=all & ~(planes[i]|planes[j]);
            const Mask root=bit(first(rest));
            Mask component=root;
            for(Mask b:chosen) if((b&axis) && (b&root)) component|=b&rest;
            assert(size(component)==9);
            bool closed=true;
            for(Mask b:chosen) if((b&axis) && (b&component) && (b&rest&~component)) {
                closed=false;
                break;
            }
            if(closed) return true;
        }
        return false;
    }

    // Remaining points must be partitioned by blocks.
    Mask incident[n][13]{};
    bool completes(Mask free) const {
        if(!free) return true;
        int best=14, pivot=-1;
        for(Mask m=free;m;m&=m-1) {
            int p=first(m), k=0;
            for(Mask b:incident[p]) if(!(b & ~free)) ++k;
            if(k<best) {
                pivot=p; best=k;
                if(!k) return false;
                if(k==1) break;
            }
        }
        for(Mask b:incident[pivot]) if(!(b & ~free) && completes(free^b)) return true;
        return false;
    }
    bool has_gap() {
        int len[n]{};
        for(Mask b:chosen) for(Mask m=b;m;m&=m-1) {
            int p=first(m);
            incident[p][len[p]++]=b;
        }
        for(int i=0;i<lines;++i) for(int j=i+1;j<lines;++j)
            if(!(chosen[i]&chosen[j]) && !completes(all ^ chosen[i] ^ chosen[j])) return true;
        return false;
    }

    std::vector<int> removed;
    void search(int depth, Mask tied) {
        if(depth==lines) {
            ++count;
            if(forbidden()) ++pencil;
            else if(has_gap()) ++gap;
            else {
                ++left;
                std::cout << "Survivor";
                for(Mask b:chosen) std::cout << ' ' << b;
                std::cout << std::endl;
            }
            return;
        }
        int pivot=-1,best=10000;
        for(int i=0;i<pairs;++i) if(degree[i]>=0 && degree[i]<best) {
            pivot=i; best=degree[i];
            if(!best) return;
            if(best==1) break;
        }
        assert(pivot>=0);
        for(int id:through[pivot]) if(rows[id].available) {
            const Row &r=rows[id];
            bool ok=true;
            // Keep the smaller of still interchangeable points when possible.
            for(Mask m=r.separates&tied;m;m&=m-1) {
                int v=twins[first(m)].second;
                if((r.points&bit(v)) && !(pairmask[pivot]&bit(v))) ok=false;
            }
            if(!ok) continue;
            chosen[depth]=r.points;
            auto checkpoint=removed.size();
            for(int col:r.cols) {
                for(int j:through[col]) if(rows[j].available) {
                    rows[j].available=false;
                    removed.push_back(j);
                    for(int k:rows[j].cols) --degree[k];
                }
                assert(degree[col]==0);
                degree[col]=-1;
            }
            search(depth+1,tied & ~r.separates);
            for(int col:r.cols) degree[col]=0;
            while(removed.size()>checkpoint) {
                int j=removed.back(); removed.pop_back();
                rows[j].available=true;
                for(int k:rows[j].cols) ++degree[k];
            }
        }
    }
};

int main() {
    for(int d:{2,3}) {
        Case c(d);
        c.search(0,bit(c.twins.size())-1);
        std::cout << d << " " << c.rows.size() << " " << c.count << " "
                  << c.pencil << " " << c.gap << " " << c.left << std::endl;
        if(c.left) return 1;
    }
}
