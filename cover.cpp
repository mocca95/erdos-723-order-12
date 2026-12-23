#ifdef NDEBUG
#error Assertions required
#endif
// Steiner triples, parallel classes and exact cover of disjoint block pairs.
#include <algorithm>
#include <array>
#include <fstream>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
// One pivot per search node. The verifier reconstructs all children.
ofstream trace;

using Class = array<int,9>;
constexpr int blocks=117, pairs=4680;
struct System {
    vector<int> t, star[27];
    vector<Class> classes;
    int col[blocks][blocks]{};
    Class path{};
    void add(int i,int j,int k) {
        for(int x:{i,j,k}) star[x].push_back((int)t.size());
        t.push_back((1<<i)|(1<<j)|(1<<k));
    }
    System(int mask,string rhs) {
        assert(rhs.size()==12);
        for(int i=0;i<9;++i) add(3*i,3*i+1,3*i+2);
        int l=0;
        for(int a=0;a<9;++a) for(int b=a+1;b<9;++b) for(int c=b+1;c<9;++c) {
            if((a/3+b/3+c/3)%3 || (a+b+c)%3) continue;
            int m=l<4?0:(mask>>(2*(l-4)))&3;
            int s=(m&1)?-1:1, u=(m&2)?-1:1;
            for(int x=0;x<3;++x) for(int y=0;y<3;++y) {
                int z=(9+u*(rhs[l]-'0'-x-s*y))%3;
                add(3*a+x,3*b+y,3*c+z);
            }
            ++l;
        }
        assert(t.size()==blocks);
        int n=0;
        for(int i=0;i<blocks;++i) for(int j=0;j<i;++j) {
            assert(__builtin_popcount(t[i]&t[j])<=1);
            if(!(t[i]&t[j])) col[i][j]=col[j][i]=++n;
        }
        assert(n==pairs);
        enumerate((1<<27)-1,0);
    }
    void enumerate(int unused,int d) {
        if(!unused) {assert(d==9); classes.push_back(path); return;}
        for(int i:star[__builtin_ctz(unused)]) if((t[i]&unused)==t[i]) {
            path[d]=i;
            enumerate(unused^t[i],d+1);
        }
    }
};

using Bits=unsigned long long;
struct Level {
    unsigned short freq[pairs+1];
    Bits live[1024];
};
struct Search {
    vector<array<unsigned short,36>> rows;
    vector<vector<int>> candidates;
    vector<vector<Bits>> incompatible;
    vector<Level> state;
    int words;
    long long nodes=0;
    int depth=0;
    explicit Search(const System &s) : candidates(pairs+1), state(131) {
        const int n=(int)s.classes.size();
        words=(n+63)/64; assert(n>0 && n<65535 && words<=1024);
        vector<vector<Bits>> incident(pairs+1,vector<Bits>(words));
        for(int i=0;i<n;++i) {
            const Class &r=s.classes[i];
            array<unsigned short,36> ids{};
            int a=0;
            for(int j=0;j<9;++j) for(int h=0;h<j;++h) {
                int k=s.col[r[j]][r[h]];
                ids[a++]=k;
                candidates[k].push_back(i);
                incident[k][i/64]|=1ULL<<(i%64);
                ++state[0].freq[k];
            }
            rows.push_back(ids);
            state[0].live[i/64]|=1ULL<<(i%64);
        }
        incompatible.assign(n,vector<Bits>(words));
        for(int i=0;i<n;++i) for(int k:rows[i])
            for(int w=0;w<words;++w) incompatible[i][w]|=incident[k][w];
    }
    bool solve(int d) {
        ++nodes; depth=max(depth,d);
        Level &v=state[d];
        // Already covered columns have the sentinel 65535.
        int k=0,best=65535;
        for(int x=1;x<=pairs;++x) if(v.freq[x]<best) {
            k=x; best=v.freq[x];
            if(!best) break;
        }
        if(!k) return true;
        trace << k << ' ';
        if(!best) return false;
        Level &a=state[d+1];
        for(int i:candidates[k]) if((v.live[i/64]>>(i%64))&1) {
            copy(v.freq,v.freq+pairs+1,a.freq);
            for(int x:rows[i]) a.freq[x]=65535;
            int missing=0;
            for(int w=0;w<words;++w) {
                Bits diff=v.live[w]&incompatible[i][w];
                a.live[w]=v.live[w]^diff;
                while(diff) {
                    int r=64*w+__builtin_ctzll(diff);
                    for(int x:rows[r]) if(!--a.freq[x]) {missing=x; break;}
                    if(missing) break;
                    diff&=diff-1;
                }
                if(missing) break;
            }
            if(missing) {
                ++nodes; depth=max(depth,d+1);
                trace << missing << ' ';
                continue;
            }
            for(int x:rows[i]) a.freq[x]=65535;
            if(solve(d+1)) return true;
        }
        return false;
    }
};

int main(int argc, char **argv) {
    assert(argc==2); trace.open(argv[1]); assert(trace);
    int w;
    string rhs;
    while(cin>>w>>rhs) {
        System s(w,rhs);
        if(w==0 && rhs=="000000000000") continue; // affine case, Tomar
        Search search(s);
        if(search.solve(0)) {cerr<<"COVER "<<w<<" "<<rhs<<endl; return 1;}
        trace << '\n';
        cout<<w<<" "<<rhs<<" "<<s.classes.size()<<" "<<search.nodes<<" "<<search.depth<<endl;
    }
    trace.close(); assert(trace);
}
